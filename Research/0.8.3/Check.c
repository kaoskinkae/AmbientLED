#include <CoreFoundation/CoreFoundation.h>
#include <xpc/xpc.h>
#include <IOKit/IOKitLib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <assert.h>
#include "boot.h"
int main(void){
    char path[]="/private/tmp/ambient-test.XXXXXX";
    assert(mkdtemp(path)&&!chdir(path));
    unsigned v;
    assert(!load("rgb",getuid(),&v));
    unsigned tests[]={0x9900ff,0,0x1000000,255,0xffffff};
    for(int i=0;i<5;i++){
        assert(store("rgb",tests[i])&&load("rgb",getuid(),&v)&&v==tests[i]);
    }
    assert(!store("rgb",0x1000001)&&load("rgb",getuid(),&v)&&v==0xffffff);
    assert(!load("rgb",getuid()+1,&v));
    assert(!symlink("rgb","link")&&!load("link",getuid(),&v));
    assert(!truncate("rgb",2)&&!load("rgb",getuid(),&v));
    unlink("link");unlink("rgb");chdir("/");rmdir(path);
    puts("Storage tests passed");
    io_service_t s=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("Z390AmbientLED"));
    if(!s||!ready(s)||!number(s,CFSTR("AmbientLastSessionCommand"),&v))return 2;
    printf("Read-only seed #%06X\n",v);
    IOObjectRelease(s);
}
