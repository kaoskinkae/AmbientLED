#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <errno.h>
#include <syslog.h>
#include <os/log.h>
#define PROFILE "/private/var/db/local.z390.AmbientLED.rgb"
typedef struct { uint32_t magic, command, inverse; } Record;
static bool load(const char *path,uid_t owner,unsigned *v){
    int fd=open(path,O_RDONLY|O_NOFOLLOW|O_NONBLOCK|O_CLOEXEC);
    if(fd<0)return false;
    struct stat st;
    Record r;
    bool ok=!fstat(fd,&st)&&S_ISREG(st.st_mode)&&st.st_uid==owner&&
        !(st.st_mode&077)&&st.st_nlink==1&&st.st_size==sizeof(r)&&
        read(fd,&r,sizeof(r))==sizeof(r)&&r.magic==0x52474201&&
        r.command<=0x1000000&&r.inverse==~r.command;
    close(fd);
    if(ok)*v=r.command;
    return ok;
}
static bool store(const char *path,unsigned v){
    if(v>0x1000000)return false;
    char tmp[PATH_MAX];
    if(snprintf(tmp,sizeof tmp,"%s.XXXXXX",path)>=(int)sizeof tmp)return false;
    int fd=mkstemp(tmp);
    if(fd<0)return false;
    Record r={0x52474201,v,~v};
    bool ok=!fchmod(fd,0600)&&write(fd,&r,sizeof(r))==sizeof(r)&&!fsync(fd);
    if(close(fd))ok=false;
    if(ok&&!rename(tmp,path))return true;
    unlink(tmp);
    return false;
}
static bool number(io_service_t s,CFStringRef key,unsigned *v){
    CFTypeRef n=IORegistryEntryCreateCFProperty(s,key,NULL,0);
    int val=0;
    bool ok=n&&CFGetTypeID(n)==CFNumberGetTypeID()&&CFNumberGetValue(n,kCFNumberIntType,&val)&&val>=0;
    if(n)CFRelease(n);
    if(ok)*v=val;
    return ok;
}
static bool ready(io_service_t s){
    unsigned p,a,b;
    CFTypeRef w=IORegistryEntryCreateCFProperty(s,CFSTR("RGBWritable"),NULL,0);
    bool ok=w==kCFBooleanTrue;
    if(w)CFRelease(w);
    return ok&&number(s,CFSTR("AmbientLEDProtocol"),&p)&&p==2&&
        number(s,CFSTR("SIVId"),&a)&&a==0x40040607&&
        number(s,CFSTR("LedId"),&b)&&b==0x0143104f;
}
static bool transmit(io_service_t s,unsigned v){
    if(v>0x1000000||!ready(s))return false;
    CFNumberRef n=CFNumberCreate(NULL,kCFNumberIntType,&v);
    bool ok=n&&IORegistryEntrySetCFProperty(s,CFSTR("AmbientRGB"),n)==KERN_SUCCESS;
    if(n)CFRelease(n);
    return ok;
}
static bool changed;
static void restore(unsigned attempts){
    if(changed)return;
    io_service_t s=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("Z390AmbientLED"));
    if(s&&ready(s)){
        unsigned v;
        if(number(s,CFSTR("AmbientLastSessionCommand"),&v)){
            // A successful command in this boot always wins, including installation.
            if(!store(PROFILE,v))os_log_error(OS_LOG_DEFAULT,"AmbientLED initial save failed");
        }else if(load(PROFILE,0,&v)){
            struct stat console;
            int uid=stat("/dev/console",&console)?-1:(int)console.st_uid;
            bool ok=transmit(s,v);
            os_log(OS_LOG_DEFAULT,"AmbientLED boot command=%{public}u success=%{public}d console=%{public}d",v,ok,uid);
        }
        IOObjectRelease(s);
        return;
    }
    if(s)IOObjectRelease(s);
    if(attempts)dispatch_after(dispatch_time(DISPATCH_TIME_NOW,NSEC_PER_SEC),dispatch_get_main_queue(),^{restore(attempts-1);});
}
