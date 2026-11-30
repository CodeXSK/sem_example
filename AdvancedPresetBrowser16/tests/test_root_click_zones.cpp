#include "PresetSidebar.h"
#include <cassert>
#include <limits>
int main(){
 const std::wstring list=L"-Init-=0,Bass - Deep=7,All - Actual=12,>>>>User,Kicks - 303=70,All - User sound=71,Bank - X - Bass - N=80,Bank - X - All - Actual=81,Bank - Plain - Name=90,<<<<";
 const std::wstring bank=L"B1:X",plain=L"B5:Plain";
 const std::wstring roots[]={L"F",L"U",bank,plain};
 const int counts[]={3,2,2,1};
 for(int j=0;j<4;++j){
  auto m=presetBrowserView(list,presetAllKey(roots[j]),true,nullptr,L"",true,false);
  assert(m.selected==presetAllKey(roots[j])&&m.content.size()==static_cast<size_t>(counts[j]));
  int root=presetFindNav(m.navigation,roots[j]);assert(root>=0&&presetHasChildren(m.navigation,root));
  assert(m.navigation[root+1].name==L"All"&&m.navigation[root+1].key==m.selected&&m.navigation[root+1].depth==1);
  assert(m.navigation[root+1].kind==3);
  if(j<3){int real=presetFindNav(m.navigation,roots[j]+L"3:All");assert(real>=0&&m.navigation[real].name==L"All (category)");}
  if(j>0){assert(presetToggleDrawer(m.navigation,L"",root)==roots[j]);assert(presetToggleDrawer(m.navigation,roots[j],root).empty());}
  for(const auto& p:m.content){int id=p.id;auto next=presetBrowserView(list,m.selected,true,&id,L"",false,false);assert(next.selected==m.selected&&presetContainsChoice(next,id));}
 }
 auto user=presetBrowserView(list,L"U5:Kicks",true,nullptr,L"",true,false);assert(user.selected==L"U5:Kicks"&&user.content.size()==1&&user.content[0].id==70);
 auto expansion=presetBrowserView(list,bank+L"4:Bass",true,nullptr,L"",true,false);assert(expansion.selected==bank+L"4:Bass"&&expansion.content[0].id==80);
 int id=70;auto reveal=presetBrowserView(list,presetFactoryAllKey(),true,&id,L"",true,true);assert(reveal.selected==presetAllKey(L"U")&&presetContainsChoice(reveal,id));
 auto removed=presetBrowserView(L"-Init-=0",presetAllKey(bank),true,nullptr,L"",true,false);assert(removed.selected==presetFactoryAllKey());
 assert(!presetDrawerArrowHit(6,6,106));assert(!presetDrawerArrowHit(85.999f,6,106));assert(presetDrawerArrowHit(86,6,106));assert(presetDrawerArrowHit(105.999f,6,106));assert(!presetDrawerArrowHit(106,6,106));
 assert(!presetDrawerArrowHit(std::numeric_limits<float>::quiet_NaN(),6,106));assert(!presetDrawerArrowHit(6,6,6));assert(!presetDrawerArrowHit(6,8,2));
 for(int width=20;width<600;++width){float right=6.f+width,split=presetDrawerSplit(6,right);assert(!presetDrawerArrowHit(split-0.01f,6,right));assert(presetDrawerArrowHit(split,6,right));assert(presetDrawerArrowHit((split+right)*0.5f,6,right));}
}
