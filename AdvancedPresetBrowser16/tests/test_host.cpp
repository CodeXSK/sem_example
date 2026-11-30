#include "PresetRows.h"
#include <cassert>
int main(){
 // The stock Patch Browser emits a flat list of categories with explicit host indices.
 auto r=presetRows(L">>>>Bass,Deep=2,<<<<,>>>>User,Disk preset=1,<<<<,>>>>Other,-Init-=0",true,true,{L"F4:Bass"});
 assert(r.size()==6&&r[2].id==2&&r[3].id==0&&r[5].id==1);
 auto b=presetRows(L"",true,true);assert(b.size()==1);
}
