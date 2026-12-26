#pragma once
static constexpr unsigned multi=0x1000000;
template<class Bus> static bool applyColor(Bus &b,unsigned value) {
    if(value>multi || b.read(32)!=0x86 || b.read(33)!=0x88) return false;
    auto old=b.read(7);
    if(old>15)return false;
    b.write(7,0);
    bool ok=b.read(7)==0;
    if(ok){
        auto a=b.read(192),m=b.read(193),n=b.read(194);
        ok=m==0 && ((a==127 && n==144)||(a==15 && n==16));
    }
    if(ok && value==multi){
        b.write(192,0); b.write(193,0); b.write(194,144); b.write(192,127);
        ok=b.read(192)==127 && b.read(193)==0 && b.read(194)==144;
    } else if(ok){
        unsigned char frame[]={15,0,16,(unsigned char)(value>>16),(unsigned char)(value>>8),(unsigned char)value};
        for(unsigned char i=0;i<6;i++)b.write((unsigned char)(192+i),frame[i]);
        for(unsigned char i=0;i<6;i++)if(b.read((unsigned char)(192+i))!=frame[i])ok=false;
    }
    b.write(7,old);
    return ok;
}
