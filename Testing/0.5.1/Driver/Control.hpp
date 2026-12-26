#include "Color.hpp"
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
    bool run(IOSimpleLock *l, unsigned value) {
        auto flags=IOSimpleLockLockDisableInterrupt(l);
        index(0x87); index(1); index(0x55); index(0x55);
        bool ok=applyColor(*this,value);
        write(2,2);
        IOSimpleLockUnlockEnableInterrupt(l,flags);
        return ok;
    }
};
IOReturn Z390AmbientLED::setProperties(OSObject *props) {
    if (IOUserClient::clientHasPrivilege(current_task(),kIOClientPrivilegeAdministrator)!=kIOReturnSuccess)
        return kIOReturnNotPrivileged;
    auto dict=OSDynamicCast(OSDictionary,props);
    if(!dict || dict->getCount()!=1 || !dict->getObject("AmbientRGB"))
        return kIOReturnUnsupported;
    auto siv=OSDynamicCast(OSNumber,getProperty("SIVId"));
    auto lid=OSDynamicCast(OSNumber,getProperty("LedId"));
    if(!siv || !lid || siv->unsigned32BitValue()!=0x40040607 || lid->unsigned32BitValue()!=0x0143104f)
        return kIOReturnNotReady;
    auto number=OSDynamicCast(OSNumber,dict->getObject("AmbientRGB"));
    if(!number || number->unsigned64BitValue()>multi) return kIOReturnBadArgument;
    if(!__sync_bool_compare_and_swap(&used,0,1)) return kIOReturnBusy;
    auto l=IOSimpleLockAlloc();
    IOReturn result=kIOReturnNoMemory;
    if(l){
        ITEPort port;
        result=port.run(l,number->unsigned32BitValue())?kIOReturnSuccess:kIOReturnIOError;
        IOSimpleLockFree(l);
    }
    __sync_lock_release(&used);
    return result;
}
