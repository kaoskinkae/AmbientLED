#include <CoreFoundation/CoreFoundation.h>
#include <xpc/xpc.h>
#include <IOKit/IOKitLib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <assert.h>
#include "boot.h"
#define LABEL "local.z390.AmbientLED.rgb"
static bool valid(xpc_object_t m){
    xpc_object_t v=xpc_dictionary_get_value(m,"rgb");
    return v && xpc_dictionary_get_count(m)==1 && xpc_get_type(v)==XPC_TYPE_UINT64 &&
        xpc_uint64_get_value(v)<=0x1000000;
}
static bool apply(uid_t user,xpc_object_t m){
    struct stat console;
    if(!valid(m)||user<501||stat("/dev/console",&console)||console.st_uid!=user)return false;
    io_service_t s=IOServiceGetMatchingService(kIOMainPortDefault,IOServiceMatching("Z390AmbientLED"));
    if(!s)return false;
    unsigned v=(unsigned)xpc_dictionary_get_uint64(m,"rgb");
    bool ok=transmit(s,v);
    if(ok){
        changed=true;
        ok=store(PROFILE,v);
        if(!ok)os_log_error(OS_LOG_DEFAULT,"AmbientLED profile save failed");
    }
    IOObjectRelease(s);
    return ok;
}
int main(int argc,char **argv){
    xpc_connection_t listener=xpc_connection_create_mach_service(LABEL,dispatch_get_main_queue(),XPC_CONNECTION_MACH_SERVICE_LISTENER);
    if(!listener || xpc_connection_set_peer_code_signing_requirement(listener, "identifier \"local.z390.AmbientLED\" and cdhash H\"" HASH "\""))return 2;
    if(argc==2 && !strcmp(argv[1],"--test")){
        xpc_object_t m=xpc_dictionary_create_empty();
        assert(!valid(m));
        xpc_dictionary_set_string(m,"rgb","blue");assert(!valid(m));
        xpc_dictionary_set_uint64(m,"rgb",0x1000001);assert(!valid(m));
        xpc_dictionary_set_uint64(m,"rgb",0x1000000);assert(valid(m));
        xpc_dictionary_set_uint64(m,"rgb",0);assert(valid(m));
        xpc_dictionary_set_uint64(m,"rgb",255);assert(valid(m));
        xpc_dictionary_set_bool(m,"extra",true);assert(!valid(m));
        return 0;
    }
    if(geteuid()!=0)return 1;
    xpc_connection_set_event_handler(listener,^(xpc_object_t peer){
        if(xpc_get_type(peer)!=XPC_TYPE_CONNECTION)return;
        xpc_connection_set_target_queue(peer,dispatch_get_main_queue());
        xpc_connection_set_event_handler(peer,^(xpc_object_t m){
            if(xpc_get_type(m)!=XPC_TYPE_DICTIONARY)return;
            xpc_object_t r=xpc_dictionary_create_reply(m);
            if(!r)return;
            xpc_dictionary_set_bool(r,"ok",apply(xpc_connection_get_euid(peer),m));
            xpc_connection_send_message(peer,r);
            xpc_release(r);
        });
        xpc_connection_resume(peer);
    });
    xpc_connection_resume(listener);
    dispatch_async(dispatch_get_main_queue(),^{restore(30);});
    dispatch_main();
}
