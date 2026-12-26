#include <initializer_list>
#include "Rojo.hpp"
#include <cassert>
#include <cstring>
struct Mock {
 unsigned char data[256]={};
 int writes=0;
 Mock(){data[7]=4;data[32]=0x86;data[33]=0x88;data[192]=127;data[194]=144;data[195]=31;data[196]=33;data[197]=100;}
 unsigned char read(int i){return data[i];}
 void write(int i,int v){assert(i==7||(i>=192&&i<=197&&data[7]==0)); data[i]=v;if(i!=7)writes++;}
};
int main(){
 Mock a,orig;
 LedFrame saved={};
 assert(transferLED(a,saved,false)&&a.data[7]==4);
 assert(!memcmp(a.data+192,redFrame.r,6));
 assert(transferLED(a,saved,true)&&!memcmp(a.data,orig.data,256));
 for(int i:{32,33,192,193,194}) {
   Mock b;b.data[i]^=1;assert(!transferLED(b,saved,false)&&!b.writes&&b.data[7]==4);
 }
 Mock c;assert(transferLED(c,saved,false));c.data[195]=10;
 assert(!transferLED(c,saved,true)&&c.writes==6);
}
