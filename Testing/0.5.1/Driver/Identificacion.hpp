#pragma once
#include <IOKit/IOLocks.h>

// Consultas fijas de identificación de Gigabyte. No se aceptan órdenes de usuario.
template<unsigned command>
static unsigned readBoardID(IOSimpleLock *lock) {
    static_assert(command == 0xb364 || command == 0xb464, "Unknown query");
    uint64_t status = command, value = 0, port = 0xb2, c = 0, s = 0, d = 0;
    auto flags = IOSimpleLockLockDisableInterrupt(lock);
    asm volatile("outb %%al, %%dx\n\toutb %%al, $0xeb\n\toutb %%al, $0xeb"
        : "+a"(status), "+b"(value), "+d"(port), "+c"(c), "+S"(s), "+D"(d)
        : : "memory", "cc");
    IOSimpleLockUnlockEnableInterrupt(lock, flags);
    const unsigned id = static_cast<unsigned>(value);
    return status == 0 && id != 0xffffffffU ? id : 0;
}

static void probeBoard(IOService *service) {
    const char *state = "NoLock";
    {
        auto lock = IOSimpleLockAlloc();
        if (lock) {
            unsigned siv = readBoardID<0xb364>(lock);
            unsigned lid = (siv >> 28) == 4 ? readBoardID<0xb464>(lock) : 0;
            IOSimpleLockFree(lock);
            if (siv) service->setProperty("SIVId", siv, 32);
            if (lid) service->setProperty("LedId", lid, 32);
            state = !siv ? "NoSIV" : (siv >> 28) != 4 ? "OtherPlatform" :
                    !lid ? "NoLID" : "IDs";
        }
    }
    service->setProperty("ProbeState", state);
}
