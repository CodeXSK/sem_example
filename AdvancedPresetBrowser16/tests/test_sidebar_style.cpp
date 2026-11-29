#include "PresetSidebar.h"
#include "PresetDisplay.h"
#include <cassert>
int main(){
 const std::wstring list=L">>>>Other,Bass - Deep=7,Drums - Kick=9,Synth - Lead=10,<<<<,>>>>User,303 kick=70,>>>>Custom,More=71,<<<<,<<<<";
 auto f=presetSidebar(list,L"F",true);auto u=presetSidebar(list,L"U",true);
 assert(f.navigation.size()==6);assert(u.navigation.size()==f.navigation.size());
 auto lines=presetNavLines(f.navigation,20,0);assert(lines==presetNavLines(u.navigation,20,0));
 assert(f.navigation[lines[0]].key==L"F");assert(f.navigation[lines[1]].name==L"Bass");assert(f.navigation[lines[4]].key==L"U");
 assert(u.content.size()==2&&u.content[0].id==70);
 for(int capacity=0;capacity<=20;++capacity)for(int offset=-5;offset<20;++offset){auto visible=presetNavLines(f.navigation,capacity,offset);assert((int)visible.size()<=capacity); for(int idx:visible)assert(idx>=0&&idx<(int)f.navigation.size());if(capacity>=2){assert(std::find(visible.begin(),visible.end(),0)!=visible.end());assert(std::any_of(visible.begin(),visible.end(),[&](int i){return f.navigation[i].key==L"U";}));}}
 auto plain=presetSidebar(L">>>>Other,Init=0,<<<<,>>>>User,Custom=3,<<<<",L"F",false); auto p=presetNavLines(plain.navigation,15,0);assert(p.size()==2&&plain.navigation[p[1]].key==L"U");
 auto empty=presetSidebar(L"",L"U",true);assert(presetNavLines(empty.navigation,15,0).size()==1);
 assert(presetDisplayLabel(L"-Init- \U0001f525")==L"-Init-");
 assert(presetDisplayLabel(L"\U0001f525 \u039c\u03c0\u03ac\u03c3\u03bf")==L"\u039c\u03c0\u03ac\u03c3\u03bf");
 assert(presetDisplayLabel(L"\U0001f469\u200d\U0001f4bb Cyber")==L"Cyber");
 assert(presetDisplayLabel(L"\U0001f1ec\U0001f1f7 Bass")==L"Bass");
 assert(presetDisplayLabel(L"A \u2764\ufe0f B")==L"A B");
 assert(presetDisplayLabel(L"1\ufe0f\u20e3 Bass")==L"Bass");
 assert(presetDisplayLabel(L"\U0001f525")==L"(Unnamed)");
 assert(presetDisplayLabel(L"C# 303-kick \u266d \u65e5\u672c\u8a9e")==L"C# 303-kick \u266d \u65e5\u672c\u8a9e");
 // Display filtering is never applied to the model's labels or IDs.
 auto emoji=presetSidebar(L"Bass - \U0001f525 Deep=83",L"F",true);assert(emoji.content[0].id==83&&emoji.content[0].name==L"\U0001f525 Deep");
 std::wstring big=L">>>>Other"; for(int i=0;i<512;++i)big+=L",P"+std::to_wstring(i)+L"="+std::to_wstring(100+i);big+=L",<<<<,>>>>User";for(int i=0;i<300;++i)big+=L",U"+std::to_wstring(i)+L"="+std::to_wstring(1000+i);big+=L",<<<<";
 assert(presetSidebar(big,L"F",true).content.size()==512);assert(presetSidebar(big,L"U",true).content.size()==300);
}
