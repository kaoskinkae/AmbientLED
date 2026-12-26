#pragma once
struct LedFrame { unsigned char r[6]; };
static bool cycle(const LedFrame &f) {
    return f.r[0]==0x7f && f.r[1]==0 && f.r[2]==0x90;
}
static constexpr LedFrame redFrame={{15,0,16,255,0,0}};
template<class Bus> static bool transferLED(Bus &bus, LedFrame &old, bool restore) {
    if (bus.read(0x20)!=0x86 || bus.read(0x21)!=0x88) return false;
    auto previous=bus.read(7);
    if(previous>0x0f) return false;
    bus.write(7,0);
    bool ok=bus.read(7)==0;
    LedFrame current={};
    if(ok) for(int i=0;i<6;i++) current.r[i]=bus.read(static_cast<unsigned char>(0xc0+i));
    if(!restore) { old=current; ok=ok && cycle(old); }
    else {
        ok=ok && cycle(old);
        for(int i=0;i<6;i++) if(current.r[i]!=redFrame.r[i]) ok=false;
    }
    if(ok) {
        if(restore) {
            for(int i=3;i<6;i++) bus.write(static_cast<unsigned char>(0xc0+i),old.r[i]);
            bus.write(0xc0,0); bus.write(0xc1,0); bus.write(0xc2,0x90); bus.write(0xc0,0x7f);
        } else for(int i=0;i<6;i++) bus.write(static_cast<unsigned char>(0xc0+i),redFrame.r[i]);
    }
    bus.write(7,previous);
    return ok;
}
