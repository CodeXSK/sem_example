#include "PresetSidebar.h"
#include "PresetFolderIcon.h"
#include <cassert>
#include <random>
#include <limits>
int main(){
 auto plain=presetSidebar(L">>>>Other,Bass - Deep=7,Drums - Kick=9,<<<<,>>>>User,MyPreset=70,<<<<",L"F",true);
 const std::wstring closed;auto lines=presetDrawerLines(plain.navigation,closed);assert(lines.size()==4);
 assert(presetToggleDrawer(plain.navigation,closed,presetFindNav(plain.navigation,L"U"))==closed);
 const std::wstring list=L">>>>Other,-Init-=0,Bass - Deep=7,Drums - Kick=9,<<<<,>>>>User,303 kick=70,Kicks - 808=71,Leads - Analog - Warm=72,Bank - Cyberpunk Vol. 1 - Bass - Neural=80,Bank - Cyberpunk Vol. 1 - Drums - Heavy=81,Bank - Plain Bank - Simple=82,<<<<,>>>>Bank: Native Pack,>>>>Drums,Hit=90,<<<<,<<<<";
 auto m=presetSidebar(list,L"F",true);const auto& nav=m.navigation;
 const auto bank=L"B"+presetKeyPart(L"Cyberpunk Vol. 1");const auto bankPlain=L"B"+presetKeyPart(L"Plain Bank");const auto native=L"B"+presetKeyPart(L"Native Pack");
 assert(m.content.size()==3);assert(presetSidebar(list,L"U",true).content.size()==3);assert(presetSidebar(list,bank,true).content.size()==2);assert(presetSidebar(list,bankPlain,true).content[0].id==82);assert(presetSidebar(list,native,true).content[0].id==90);
 auto initial=presetDrawerLines(nav,closed);assert(initial.size()==7); // five roots + two Factory categories
 auto u=presetDrawerLines(nav,L"U");assert(u.size()==10); // five roots + two Factory + three User
 const auto has=[&](const std::vector<int>& rows,const std::wstring& key){return std::find(rows.begin(),rows.end(),presetFindNav(nav,key))!=rows.end();};
 assert(has(initial,L"F4:Bass")&&has(u,L"F4:Bass"));
 assert(!has(initial,L"U5:Leads")&&has(u,L"U5:Leads"));
 assert(!has(initial,bank+L"5:Drums")&&!has(u,bank+L"5:Drums"));
 for(auto key:{std::wstring(L"F"),std::wstring(L"U"),bank,bankPlain,native}){int i=presetFindNav(nav,key);assert(i>=0&&presetHasFolderIcon(nav[i].kind));assert(has(initial,key)&&has(u,key));}
 assert(!presetHasFolderIcon(3));
 assert(presetToggleDrawer(nav,L"U",presetFindNav(nav,L"F"))==L"U");
 assert(presetToggleDrawer(nav,closed,presetFindNav(nav,L"F"))==closed);
 assert(presetToggleDrawer(nav,closed,presetFindNav(nav,L"U"))==L"U");
 assert(presetToggleDrawer(nav,L"U",presetFindNav(nav,L"U"))==closed);
 assert(presetToggleDrawer(nav,L"U",presetFindNav(nav,bank))==bank);
 assert(presetToggleDrawer(nav,L"U",presetFindNav(nav,bankPlain))==L"U");
 assert(presetToggleDrawer(nav,L"U",presetFindNav(nav,L"F4:Bass"))==L"U");
 assert(presetResolveDrawer(nav,closed)==closed&&presetResolveDrawer(nav,L"U")==L"U");
 assert(presetResolveDrawer(plain.navigation,L"U")==closed);
 assert(presetResolveDrawer(nav,L"F")==closed&&presetResolveDrawer(nav,L"missing")==closed);
 int id=72;auto reveal=presetSidebar(list,L"F",true,&id,&closed);assert(reveal.selected==L"U");
 assert(std::any_of(reveal.content.begin(),reveal.content.end(),[&](const PresetRow& p){return p.id==id;}));
 const std::wstring user=L"U";
 reveal=presetSidebar(list,L"F",true,&id,&user);assert(reveal.selected==L"U5:Leads6:Analog"&&reveal.content[0].id==id);
 id=81;reveal=presetSidebar(list,L"U",true,&id,&user);assert(reveal.selected==bank&&reveal.content.size()==2);
 reveal=presetSidebar(list,L"U",true,&id,&bank);assert(reveal.selected==bank+L"5:Drums"&&reveal.content[0].id==id);
 id=7;reveal=presetSidebar(list,L"U",true,&id,&closed);assert(reveal.selected==L"F4:Bass"&&reveal.content[0].id==id);
 auto stale=presetSidebar(list,L"U5:Leads6:Analog",true,nullptr,&closed);assert(stale.selected==L"U");
 auto bankLines=presetDrawerLines(nav,bank);assert(has(bankLines,L"F4:Bass")&&has(bankLines,bank+L"5:Drums")&&!has(bankLines,L"U5:Leads"));
 auto noPrefix=presetSidebar(L">>>>User,Bank - X - Deep=5,Drums - Kick=6,<<<<",L"U",false);assert(noPrefix.navigation.size()==2&&noPrefix.content[0].name==L"Bank - X - Deep");
 auto noCats=presetSidebar(L"Bass - Deep=1,>>>>User,Plain=2,Bank - Pack - Name=3,<<<<",L"F",true);assert(presetResolveDrawer(noCats.navigation,closed)==closed);
 auto externalOnly=presetSidebar(L"Bass - Deep=1,>>>>User,Plain=2,Bank - Pack - Bass - Name=3,<<<<",L"F",true);assert(presetResolveDrawer(externalOnly.navigation,closed)==closed);
 std::wstring large=L">>>>Other";for(int i=0;i<512;++i)large+=L",Cat"+std::to_wstring(i)+L" - P="+std::to_wstring(i);large+=L",<<<<,>>>>User";for(int i=0;i<300;++i)large+=L",UCat"+std::to_wstring(i)+L" - P="+std::to_wstring(1000+i);large+=L",<<<<";
 auto big=presetSidebar(large,L"U",true);assert(big.content.size()==300);assert(presetSidebar(large,L"F",true).content.size()==512);auto largeLines=presetDrawerLines(big.navigation,L"U");assert(largeLines.size()==814);assert(presetNavReveal(813,0,814,5)==809);assert(presetDrawerLines(big.navigation,closed).size()==514);
 std::mt19937 rng(44);for(int j=0;j<10000;++j){int count=rng()%10000,capacity=rng()%100,offset=rng()%15000,index=rng()%15000;float track=13.f+(rng()%1000);int limit=presetNavLimit(count,capacity);int newOffset=presetNavReveal(index,offset,count,capacity);assert(newOffset>=0&&newOffset<=limit);if(index<count&&capacity>0)assert(index>=newOffset&&index-newOffset<capacity);auto g=presetScrollGeometry(track,count,capacity,newOffset);assert(g.thumb>=0&&g.thumb<=track&&g.position>=0&&g.position+g.thumb<=track+0.001f);if(limit>0&&capacity>0&&g.thumb<track){assert(presetDragOffset(0,0,track,g.thumb,limit,0)==0);assert(presetDragOffset(track,0,track,g.thumb,limit,0)==limit);}}
 assert(presetDragOffset(std::numeric_limits<float>::quiet_NaN(),0,100,20,10,3)==3);
}
