#include <IOKit/IOService.h>
#include <mach/kmod.h>

#ifdef LED_DIAGNOSTIC
#include "Identificacion.hpp"
#endif

class Z390AmbientLED : public IOService {
    OSDeclareDefaultStructors(Z390AmbientLED)
#if defined(RED_TEST) || defined(RGB_CONTROL)
    int used;
public:
    IOReturn setProperties(OSObject *) override;
#endif
public:
    bool start(IOService *provider) override;
};
OSDefineMetaClassAndStructors(Z390AmbientLED, IOService)

#ifdef RED_TEST
#include "Prueba.hpp"
#elif defined(RGB_CONTROL)
#include "Control.hpp"
#endif
bool Z390AmbientLED::start(IOService *provider) {
    if (!IOService::start(provider)) return false;

    if (!setProperty("AmbientLEDProtocol", 1ULL, 32) ||
        !setProperty("RGBWritable", kOSBooleanFalse)) return false;
#ifdef LED_DIAGNOSTIC
    probeBoard(this);
#endif
#ifdef RED_TEST
    used=0;
    setProperty("RedTestResult","Waiting");
#endif
#ifdef RGB_CONTROL
    used=0;
    auto siv=OSDynamicCast(OSNumber,getProperty("SIVId"));
    auto lid=OSDynamicCast(OSNumber,getProperty("LedId"));
    if(siv && lid && siv->unsigned32BitValue()==0x40040607 && lid->unsigned32BitValue()==0x0143104f){
        setProperty("AmbientLEDProtocol",2ULL,32);
        setProperty("RGBWritable",kOSBooleanTrue);

        // Label the existing Intel bridge only on the recognized board.
        // Leave firmware and OpenCore customizations intact.
        char model[] = "Intel Z390 LPC Controller - Gigabyte AmbientLED (IT8688E)";
        char type[] = "LPC Controller";
        if (!provider->getProperty("model"))
            provider->setProperty("model", model, sizeof(model));
        if (!provider->getProperty("device_type"))
            provider->setProperty("device_type", type, sizeof(type));
        if (!provider->getProperty("AAPL,slot-name"))
            provider->setProperty("AAPL,slot-name", "Internal@0,31,0");
    }
#endif
    registerService();
    return true;
}

extern "C" {
extern kern_return_t _start(kmod_info_t *, void *);
extern kern_return_t _stop(kmod_info_t *, void *);
KMOD_EXPLICIT_DECL(local.z390.driver.AmbientLED, "0.5.1", _start, _stop)
__private_extern__ kmod_start_func_t *_realmain = nullptr;
__private_extern__ kmod_stop_func_t *_antimain = nullptr;
__private_extern__ int _kext_apple_cc = __APPLE_CC__;
}
