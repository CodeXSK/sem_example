#include "PresetSidebar.h"
#include "PresetLayout.h"
#include <cassert>
int main(){
 const std::wstring list=L">>>>Other,-Init-=0,Bass - Deep=7,Bass - Analog - Warm=9,Plain=11,<<<<,>>>>User,303 kick=70,<<<<";
 auto follow=[&](int id){return presetSidebar(list,L"F",true,&id);};
 assert(follow(0).selected==L"F"); assert(follow(7).selected==L"F4:Bass"); assert(follow(9).selected==L"F4:Bass6:Analog"); assert(follow(11).selected==L"F"); assert(follow(70).selected==L"U"); assert(follow(70).content[0].name==L"303 kick"); assert(follow(999).selected==L"F");
 auto a=presetSidebar(L"-Init-=1,303-kick=2,Bass - Deep=3",L"F",true); assert(a.content[0].name==L"-Init-"); assert(a.content[1].name==L"303-kick"); assert(a.content[2].name==L"Deep");
 std::wstring big=L">>>>User"; for(int i=0;i<127;++i)big+=L",P"+std::to_wstring(i)+L"="+std::to_wstring(500+i);big+=L",<<<<"; int id=626; auto b=presetSidebar(big,L"F",true,&id); assert(b.selected==L"U"); auto cells=presetLayout(b.content,10); assert(cells.back().column==12&&b.content[cells.back().index].id==id); assert(presetRevealOffset(12,0,4,13)==9); assert(presetRevealOffset(0,9,4,13)==0); assert(presetRevealOffset(10,9,4,13)==9); assert(presetRevealOffset(-1,99,4,13)==9); assert(presetRevealOffset(0,0,4,1)==0);
}
