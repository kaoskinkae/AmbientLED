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
#include "Color.hpp"
int main(){
 Mock m;
 for(unsigned v=0;v<multi;v+=257){
 assert(applyColor(m,v));assert(m.data[7]==4);
 assert((m.data[195]*65536u+m.data[196]*256u+m.data[197])==v);
 }
 assert(applyColor(m,0));assert(applyColor(m,multi));assert(m.data[192]==127&&m.data[194]==144);
 assert(!applyColor(m,multi+1));
 for(int i:{32,33,192,193,194}){Mock b;b.data[i]^=1;assert(!applyColor(b,1)&&!b.writes);}
}
