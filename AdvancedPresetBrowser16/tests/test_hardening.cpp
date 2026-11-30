#include "PresetSidebar.h"
#include <cassert>
#include <random>
int main(){
 std::vector<enum_entry> e;
 assert(parsePresetInput(L"A=2147483647",e)&&e[0].value==2147483647);
 assert(!parsePresetInput(L"A=2147483647,B",e));assert(!parsePresetInput(L"A=99999999999999999999999999",e));
 assert(!parsePresetInput(L"range",e));assert(!parsePresetInput(L"range -2147483648,2147483647",e));
 assert(parsePresetInput(L"range 2147483646,2147483647",e)&&e.size()==2);
 assert(presetUtf8(L"\u0391\u03b2\U0001f600")=="\xce\x91\xce\xb2\xf0\x9f\x98\x80");
 std::wstring deep;for(int i=0;i<100;i++)deep+=L">>>>X,";assert(presetSidebar(deep,L"F",true).content.empty());
 std::mt19937 rng(31); const std::wstring chars=L"<>=,0123456789ABC /-";
 for(int j=0;j<3000;++j){std::wstring s;for(unsigned i=0,n=rng()%250;i<n;++i)s+=chars[rng()%chars.size()];auto m=presetSidebar(s,L"U",true);assert(!m.selected.empty());}
 // Comparison with the original SDK for representative valid inputs.
 for(auto s:{L"A,B=42,C,>>>>User,D=99,<<<<",L"range -4,7",L"A=foo,B=2tail,C",L" ,A,,B,"}){assert(parsePresetInput(s,e));it_enum_list old(s);size_t i=0;for(old.First();!old.IsDone();old.Next(),++i){assert(i<e.size());assert(e[i].value==old.CurrentItem()->value&&e[i].text==old.CurrentItem()->text);}assert(i==e.size());}
}
