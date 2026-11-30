#include "PresetRows.h"
#include <cassert>
int main(){
 auto a=presetRows(L"Init=10,Warm=22",true,false); assert(a.size()==3&&a[1].id==10&&a[2].id==22);
 auto b=presetRows(L">>>>Other=0,Init=10,Warm=22,<<<<=3,>>>>User=4,Custom=50,<<<<=6",true,false); assert(b.size()==4&&b[3].kind==2&&b[2].id==22);
 auto c=presetRows(L">>>>Other,Init=10,<<<<,>>>>User,Init=50,<<<<",true,true); assert(c.size()==4&&c[1].id==10&&c[3].id==50);
 auto d=presetRows(L">>>>Other,Init=10,<<<<,>>>>User,Init=50,<<<<",false,true); assert(d.size()==3&&d[2].id==50);
 auto e=presetRows(L"Init=10,Next,>>>>User,Custom=100,<<<<",true,true); assert(e[2].id==11&&e[4].id==100);
 auto f=presetRows(L"",true,false); assert(f.size()==1);
}
