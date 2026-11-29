#include "PresetTabs.h"
#include <cassert>
int main(){
 std::wstring list=L">>>>Other"; for(int i=0;i<127;++i) list+=L",Factory "+std::to_wstring(i)+L"="+std::to_wstring(100+i); list+=L",<<<<,>>>>User"; for(int i=0;i<127;++i) list+=L",User "+std::to_wstring(i)+L"="+std::to_wstring(500+i); list+=L",<<<<";
 auto f=presetTabs(list,false); assert(f.hasUser&&!f.userSelected&&f.content.size()==127&&f.content.back().id==226);
 auto u=presetTabs(list,true); assert(u.hasUser&&u.userSelected&&u.content.size()==127&&u.content.front().id==500&&u.content.back().id==626);
 auto empty=presetTabs(L"Init=10",true); assert(!empty.hasUser&&!empty.userSelected&&empty.content.front().id==10);
 auto nested=presetTabs(L"Bass / Deep=20,>>>>User,Custom=50,<<<<",false,{L"F4:Bass"},true); assert(nested.content.size()==2&&nested.content[1].id==20);
}
