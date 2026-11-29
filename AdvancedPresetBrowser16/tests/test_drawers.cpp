#include "PresetSidebar.h"
#include "PresetFolderIcon.h"
#include <cassert>
#include <random>
#include <limits>
int main(){
 auto plain=presetSidebar(L">>>>Other,Bass - Deep=7,Drums - Kick=9,<<<<,>>>>User,MyPreset=70,<<<<",L"F",true);
 assert(presetDefaultDrawer(plain.navigation)==L"F");auto lines=presetDrawerLines(plain.navigation,L"F");assert(lines.size()==4);
 assert(presetToggleDrawer(plain.navigation,L"F",presetFindNav(plain.navigation,L"U"))==L"F");
 const std::wstring list=L">>>>Other,-Init-=0,Bass - Deep=7,Drums - Kick=9,<<<<,>>>>User,303 kick=70,Kicks - 808=71,Leads - Analog - Warm=72,Bank - Cyberpunk Vol. 1 - Bass - Neural=80,Bank - Cyberpunk Vol. 1 - Drums - Heavy=81,Bank - Plain Bank - Simple=82,<<<<,>>>>Bank: Native Pack,>>>>Drums,Hit=90,<<<<,<<<<";
 auto m=presetSidebar(list,L"F",true);const auto& nav=m.navigation;
 const auto bank=L"B"+presetKeyPart(L"Cyberpunk Vol. 1");const auto bankPlain=L"B"+presetKeyPart(L"Plain Bank");const auto native=L"B"+presetKeyPart(L"Native Pack");
 assert(m.content.size()==3);assert(presetSidebar(list,L"U",true).content.size()==3);assert(presetSidebar(list,bank,true).content.size()==2);assert(presetSidebar(list,bankPlain,true).content[0].id==82);assert(presetSidebar(list,native,true).content[0].id==90);
 assert(presetDefaultDrawer(nav)==L"U");auto u=presetDrawerLines(nav,L"U");assert(u.size()==8); // five roots + Kicks/Leads/Analog
 assert(std::find(u.begin(),u.end(),presetFindNav(nav,L"F4:Bass"))==u.end());
 for(auto key:{std::wstring(L"F"),std::wstring(L"U"),bank,bankPlain,native}){int i=presetFindNav(nav,key);assert(i>=0&&presetHasFolderIcon(nav[i].kind));assert(std::find(u.begin(),u.end(),i)!=u.end());}
 assert(!presetHasFolderIcon(3));assert(presetToggleDrawer(nav,L"U",presetFindNav(nav,L"F"))==L"F");assert(presetToggleDrawer(nav,L"F",presetFindNav(nav,L"F"))==L"");
 assert(presetResolveDrawer(nav,L"F",L"F",L"U",L"F",false)==L"U");assert(presetResolveDrawer(nav,L"F",L"F",L"U",L"F4:Bass",true)==L"F");
 assert(presetResolveDrawer(plain.navigation,L"U",L"U",L"F",L"F",false)==L"F");
 int id=72;auto reveal=presetSidebar(list,L"F",true,&id);assert(reveal.selected==L"U5:Leads6:Analog");assert(presetResolveDrawer(nav,L"F",L"U",L"U",reveal.selected,true)==L"U");
 id=81;reveal=presetSidebar(list,L"U",true,&id);assert(reveal.selected==bank+L"5:Drums");assert(reveal.content[0].id==81);assert(presetResolveDrawer(nav,L"U",L"U",L"U",reveal.selected,true)==bank);
 auto noPrefix=presetSidebar(L">>>>User,Bank - X - Deep=5,Drums - Kick=6,<<<<",L"U",false);assert(noPrefix.navigation.size()==2&&noPrefix.content[0].name==L"Bank - X - Deep");
 auto noCats=presetSidebar(L"Bass - Deep=1,>>>>User,Plain=2,Bank - Pack - Name=3,<<<<",L"F",true);assert(presetDefaultDrawer(noCats.navigation)==L"F");
 auto externalOnly=presetSidebar(L"Bass - Deep=1,>>>>User,Plain=2,Bank - Pack - Bass - Name=3,<<<<",L"F",true);assert(presetDefaultDrawer(externalOnly.navigation)==L"B4:Pack");
 std::wstring large=L">>>>Other";for(int i=0;i<512;++i)large+=L",Cat"+std::to_wstring(i)+L" - P="+std::to_wstring(i);large+=L",<<<<,>>>>User";for(int i=0;i<300;++i)large+=L",UCat"+std::to_wstring(i)+L" - P="+std::to_wstring(1000+i);large+=L",<<<<";
 auto big=presetSidebar(large,L"U",true);assert(big.content.size()==300);assert(presetSidebar(large,L"F",true).content.size()==512);auto largeLines=presetDrawerLines(big.navigation,L"U");assert(largeLines.size()==302);assert(presetNavReveal(301,0,302,5)==297);
 std::mt19937 rng(44);for(int j=0;j<10000;++j){int count=rng()%10000,capacity=rng()%100,offset=rng()%15000,index=rng()%15000;float track=13.f+(rng()%1000);int limit=presetNavLimit(count,capacity);int newOffset=presetNavReveal(index,offset,count,capacity);assert(newOffset>=0&&newOffset<=limit);if(index<count&&capacity>0)assert(index>=newOffset&&index-newOffset<capacity);auto g=presetScrollGeometry(track,count,capacity,newOffset);assert(g.thumb>=0&&g.thumb<=track&&g.position>=0&&g.position+g.thumb<=track+0.001f);if(limit>0&&capacity>0&&g.thumb<track){assert(presetDragOffset(0,0,track,g.thumb,limit,0)==0);assert(presetDragOffset(track,0,track,g.thumb,limit,0)==limit);}}
 assert(presetDragOffset(std::numeric_limits<float>::quiet_NaN(),0,100,20,10,3)==3);
}
