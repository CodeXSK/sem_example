#include "PresetViewState.h"
#include "PresetSidebar.h"
#include "PresetLayout.h"
#include <cassert>
int main(){
 const std::wstring list=L"-Init-=0,Bass - Deep=7,Drums - Kick=9,All - Actual=12,>>>>User,Kicks - 303=70,Bank - X - Bass - N=80,<<<<";
 PresetViewState v;std::wstring selected=presetFactoryAllKey(),drawer;bool factoryExpanded=true;int offset=0,navOffset=0;
 auto refresh=[&](const std::wstring& data,int id){v.observeChoice(id);const bool follow=v.needsReveal();auto model=presetBrowserView(data,selected,true,follow?&id:nullptr,drawer,factoryExpanded,v.initialReveal());if(follow&&presetContainsChoice(model,id))v.resolved();if(selected!=model.selected)offset=0;selected=model.selected;return model;};
 // Choice can precede Item List, even while the GUI is hidden.
 refresh(L"",70);assert(v.needsReveal());refresh(list,70);assert(!v.needsReveal()&&selected==presetAllKey(L"U")&&drawer.empty());
 // All is distinct from a real category with the same label, and includes only Factory.
 selected=presetFactoryAllKey();v.manualNavigation();offset=2;navOffset=3;
 auto all=refresh(list,70);assert(all.content.size()==4&&all.navigation[1].key==presetFactoryAllKey());assert(presetFindNav(all.navigation,L"F3:All")>=0);assert(all.navigation[presetFindNav(all.navigation,L"F3:All")].name==L"All (category)");
 assert(selected==presetFactoryAllKey()&&offset==2&&navOffset==3&&drawer.empty());
 // Local selection and its delayed host echo must not narrow All.
 v.localChoice(7);refresh(list,7);assert(selected==presetFactoryAllKey()&&offset==2);
 // External next/previous within the current view must retain All.
 refresh(list,9);assert(selected==presetFactoryAllKey()&&offset==2);refresh(list,7);assert(selected==presetFactoryAllKey());
 // Factory drawer collapses independently and does not change content or preset IDs.
 factoryExpanded=false;auto collapsed=refresh(list,7);auto lines=presetDrawerLines(collapsed.navigation,drawer,factoryExpanded);assert(lines.size()==3);assert(collapsed.content.size()==4&&selected==presetFactoryAllKey());
 factoryExpanded=true;assert(presetDrawerLines(collapsed.navigation,drawer,factoryExpanded).size()==7);
 // Moving outside the view reveals a root without opening its drawer.
 refresh(list,70);assert(selected==presetAllKey(L"U")&&drawer.empty());
 refresh(list,80);assert(selected==presetAllKey(L"B1:X")&&drawer.empty());
 // Unknown ID remains pending until list data arrives.
 refresh(list,99);assert(v.needsReveal());refresh(list+L",>>>>User,New - Preset=99,<<<<",99);assert(!v.needsReveal()&&selected==presetAllKey(L"U"));
 refresh(list,123);assert(v.needsReveal());selected=presetFactoryAllKey();v.manualNavigation();refresh(list,123);assert(!v.needsReveal()&&selected==presetFactoryAllKey());
 // Initial restore reveals the actual Factory category, unlike later navigation.
 PresetViewState fresh;fresh.observeChoice(0);assert(fresh.needsReveal());fresh.resolved();fresh.observeChoice(0);assert(!fresh.needsReveal());
 int id=7;auto first=presetBrowserView(list,presetFactoryAllKey(),true,&id,L"",true,true);assert(first.selected==L"F4:Bass");
 auto closed=presetBrowserView(list,L"F4:Bass",true,nullptr,L"",false,false);assert(closed.selected==L"F4:Bass"&&closed.content.size()==1);
 id=9;auto other=presetBrowserView(list,L"F4:Bass",true,&id,L"",false,false);assert(other.selected==presetFactoryAllKey()&&presetContainsChoice(other,id));
 auto empty=presetBrowserView(L"",presetFactoryAllKey(),true,nullptr,L"",true,true);assert(empty.navigation.size()==2&&empty.content.empty());
}
