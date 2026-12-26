#include "Rojo.hpp"
#include <IOKit/IOUserClient.h>
#include <IOKit/IOLib.h>
struct ITEPort {
    static void index(unsigned char v) { asm volatile("outb %0,$0x2e"::"a"(v):"memory"); }
    static void write(unsigned char reg,unsigned char v) {
        index(reg); asm volatile("outb %0,$0x2f"::"a"(v):"memory");
    }
    static unsigned char read(unsigned char reg) {
        index(reg); unsigned char v; asm volatile("inb $0x2f,%0":"=a"(v)::"memory"); return v;
    }
    bool run(IOSimpleLock *l, LedFrame &old, bool restore) {
        auto flags=IOSimpleLockLockDisableInterrupt(l);
        index(0x87); index(1); index(0x55); index(0x55);
        bool ok=transferLED(*this,old,restore);
        write(2,2);
        IOSimpleLockUnlockEnableInterrupt(l,flags);
        return ok;
    }
};
IOReturn Z390AmbientLED::setProperties(OSObject *props) {
    if (IOUserClient::clientHasPrivilege(current_task(),kIOClientPrivilegeAdministrator)!=kIOReturnSuccess)
        return kIOReturnNotPrivileged;
    auto dict=OSDynamicCast(OSDictionary,props);
    if(!dict || dict->getCount()!=1 || dict->getObject("RedTest")!=kOSBooleanTrue)
        return kIOReturnUnsupported;
    auto siv=OSDynamicCast(OSNumber,getProperty("SIVId"));
    auto lid=OSDynamicCast(OSNumber,getProperty("LedId"));
    if(!siv || !lid || siv->unsigned32BitValue()!=0x40040607 || lid->unsigned32BitValue()!=0x0143104f)
        return kIOReturnNotReady;
    if(!__sync_bool_compare_and_swap(&used,0,1)) return kIOReturnBusy;
    auto l=IOSimpleLockAlloc();
    if(!l) return kIOReturnNoMemory;
    ITEPort port;
    LedFrame old={};
    bool sent=port.run(l,old,false);
    bool restored=false;
    if(sent) {
        IOSleep(3000);
        restored=port.run(l,old,true);
    }
    IOSimpleLockFree(l);
    setProperty("RedTestResult",!sent?"Skipped":restored?"RestoreSent":"RestoreSkipped");
    return restored?kIOReturnSuccess:kIOReturnError;
}
