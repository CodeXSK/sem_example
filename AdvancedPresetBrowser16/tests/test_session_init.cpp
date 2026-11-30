#include "PresetListFacts.h"
#include "PresetViewState.h"
#include "PresetSidebar.h"
#include <cassert>
int main(){
 const std::wstring factory=L">>>>Other,-Init-=5,Kick - Heavy=7,<<<<";
 const std::wstring session=factory+L",>>>>User,+303 new demo=7,<<<<"; // duplicate id is unsafe
 assert(!presetListFacts(session,7).choiceIdentity);
 const std::wstring before=L">>>>Other,-Init-=5,Kick - Heavy=7,<<<<,>>>>User,Old=8,<<<<";
 const std::wstring after=L">>>>Other,-Init-=5,Kick - Heavy=9,<<<<,>>>>User,+303 new demo=7,Old=8,<<<<";
 PresetViewState state;std::wstring selected=presetFactoryAllKey();
 auto notify=[&](const std::wstring& list,int id){
  state.observeChoice(id);const auto facts=presetListFacts(list,id);state.observeIdentity(facts.choiceIdentity);
  const bool follow=state.needsReveal()&&facts.choiceIdentity.has_value();
  auto m=presetBrowserView(list,selected,true,follow?&id:nullptr,L"",true,state.initialReveal());
  if(follow&&presetContainsChoice(m,id))state.resolved();selected=m.selected;return m;
 };
 // Same numeric Choice now identifies a different preset, as can happen on a session restore.
 auto a=notify(before,7);assert(a.selected==L"F4:Kick");
 selected=presetFactoryAllKey();state.manualNavigation();
 auto b=notify(before,7);assert(b.selected==presetFactoryAllKey());
 auto c=notify(after,7);assert(c.selected==presetAllKey(L"U"));assert(presetContainsChoice(c,7));
 assert(c.content[0].name==L"+303 new demo");
 selected=presetFactoryAllKey();state.manualNavigation();assert(notify(after,7).selected==presetFactoryAllKey());
 // The choice can arrive before the list, including a temporarily missing index.
 auto d=notify(before,42);assert(state.needsReveal()&&!presetContainsChoice(d,42));
 auto e=notify(after+L",>>>>User,+303 saved session=42,<<<<",42);assert(e.selected==presetAllKey(L"U")&&presetContainsChoice(e,42));
 // Missing and later reused Choice on a list-only update.
 auto f=notify(before,42);assert(state.needsReveal());auto g=notify(after+L",>>>>User,New=42,<<<<",42);assert(g.selected==presetAllKey(L"U")&&!state.needsReveal());
 // Item List before Choice also works.
 notify(before,5);notify(after,5);assert(notify(after,7).selected==presetAllKey(L"U"));
 // Never pick the first preset, an arbitrary ID, a User Init, or an ambiguous Init.
 assert(presetListFacts(before,7).initId==5);
 assert(presetListFacts(L"-Init-=15,Other=1",1).initId==15);
 assert(presetListFacts(L">>>>Factory,-Init-=11,<<<<,>>>>User,-Init-=22,<<<<",22).initId==11);
 assert(!presetListFacts(L">>>>User,-Init-=22,<<<<",22).initId);
 assert(!presetListFacts(L"Init=5,Not -Init-=7,First=0",0).initId);
 assert(!presetListFacts(L"-Init-=5,Other=5",5).initId);
 assert(!presetListFacts(L"-Init-=5,-Init-=6",5).initId);
 assert(!presetListFacts(L"-Init-=-1",-1).initId);
 assert(!presetListFacts(L"-Init-=-1",-1).choiceIdentity);
 assert(presetListFacts(L"-Init- \U0001F525=15,Other=1",1).initId==15);
 assert(presetListFacts(L"-Init-=5,-Init- \U0001F525=15",1).initId==5);
 assert(!presetListFacts(L"-Init- \U0001F525=15,-Init- \U0001F525=16",1).initId);
 assert(presetListFacts(L"-Init-=5",5).choiceIdentity==presetListFacts(L">>>>Other,-Init-=5,<<<<",5).choiceIdentity);
 assert(!presetListFacts(L"",0).initId);
 assert(!presetListFacts(L">>>>Bank: X,-Init-=5,<<<<",5).initId);
 // Repeated same choice and same identity do not reset manual navigation.
 state.localChoice(7);state.observeIdentity(presetListFacts(after,7).choiceIdentity);
 selected=presetFactoryAllKey();state.manualNavigation();assert(notify(after,7).selected==presetFactoryAllKey());
}
