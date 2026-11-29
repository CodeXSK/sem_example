#include "PresetSidebar.h"
#include <cassert>
int main(){
 const std::wstring list=L">>>>Other,Kick - Factory Hit=1,Plain Factory=2,<<<<,>>>>User,Kick - 303=70,My Custom Preset=71,<<<<";
 auto view=[&](const std::wstring& key){return presetBrowserView(list,key,true,nullptr,L"U",true,false);};
 auto userKick=view(L"U4:Kick"); assert(userKick.content.size()==1&&userKick.content[0].id==70&&userKick.content[0].name==L"303");
 auto userAll=view(presetAllKey(L"U"));assert(userAll.content.size()==2&&presetContainsChoice(userAll,71)&&presetContainsChoice(userAll,70));
 auto factory=view(L"F4:Kick");assert(factory.content.size()==1&&factory.content[0].id==1);
 assert(view(presetFactoryAllKey()).content.size()==2);
 int id=71;auto revealed=presetBrowserView(list,L"U4:Kick",true,&id,L"U",true,false);assert(revealed.selected==presetAllKey(L"U")&&presetContainsChoice(revealed,id));
 const std::wstring nested=L">>>>User,Kick - Analog - 303=70,Kick - Plain Kick=71,Uncategorized=72,Leads - One=73,<<<<";
 auto n=presetBrowserView(nested,L"U4:Kick6:Analog",true,nullptr,L"U",true,false);assert(n.content.size()==1&&n.content[0].id==70);
 auto k=presetBrowserView(nested,L"U4:Kick",true,nullptr,L"U",true,false);assert(k.content.size()==2&&k.content[0].id==70&&k.content[1].id==71);
 const std::wstring bank=L">>>>User,Bank - X - Kick - Hit=80,Bank - X - Plain=81,<<<<,>>>>Bank: Y,>>>>Kick,Deep=90,<<<<,Plain=91,<<<<";
 for(auto key:{std::wstring(L"B1:X"),std::wstring(L"B1:Y")}){
  auto k=presetBrowserView(bank,key+L"4:Kick",true,nullptr,key,true,false);assert(k.content.size()==1);
  auto all=presetBrowserView(bank,presetAllKey(key),true,nullptr,key,true,false);assert(all.content.size()==2);
 }
 const std::wstring native=L">>>>User,>>>>Kick,Named=10,<<<<,Plain=11,<<<<";
 auto nk=presetBrowserView(native,L"U4:Kick",false,nullptr,L"U",true,false);assert(nk.content.size()==1&&nk.content[0].id==10);
 const std::wstring order=L">>>>User,Plain=1,Kick - A=2,Plain Again=3,Kick - B=4,<<<<";
 auto o=presetBrowserView(order,L"U4:Kick",true,nullptr,L"U",true,false);assert(o.content.size()==2&&o.content[0].id==2&&o.content[1].id==4);
 const std::wstring dup=L">>>>Other,Kick - Hit=5,Plain=6,<<<<,>>>>User,Kick - Hit=7,Plain=8,<<<<";
 assert(presetBrowserView(dup,L"F4:Kick",true,nullptr,L"U",true,false).content[0].id==5);
 assert(presetBrowserView(dup,L"U4:Kick",true,nullptr,L"U",true,false).content[0].id==7);
}
