#include "PresetSidebar.h"
#include <cassert>
int main(){
 auto e=presetSidebar(L"",L"F",false); assert(e.navigation.size()==1&&e.content.empty());
 auto f=presetSidebar(L"Init=10,Bass / Deep=20,Bass / Warm=21,Leads / Bright=22",L"F",true); assert(f.navigation.size()==3&&f.content.size()==4);
 auto b=presetSidebar(L"Init=10,Bass / Deep=20,Bass / Warm=21,Leads / Bright=22",L"F4:Bass",true); assert(b.content.size()==2&&b.content[0].id==20);
 auto gone=presetSidebar(L"Init=10",L"U",true); assert(gone.selected==L"F"&&gone.content[0].id==10);
 std::wstring list=L">>>>Other"; for(int i=0;i<127;++i)list+=L",P"+std::to_wstring(i)+L"="+std::to_wstring(100+i); list+=L",<<<<,>>>>User";for(int i=0;i<127;++i)list+=L",U"+std::to_wstring(i)+L"="+std::to_wstring(500+i);list+=L",<<<<";
 auto a=presetSidebar(list,L"F",false); auto u=presetSidebar(list,L"U",false); assert(a.navigation.size()==2&&a.content.size()==127&&a.content.back().id==226);assert(u.content.size()==127&&u.content.back().id==626);
 auto n=presetSidebar(L"Bass / Analog / Deep=5",L"F4:Bass6:Analog",true);assert(n.content.size()==1&&n.content[0].id==5);
}
