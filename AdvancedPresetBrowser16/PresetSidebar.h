#pragma once
#include "PresetRows.h"
#include <cmath>
struct SidebarModel { std::vector<PresetRow> navigation, content; std::wstring selected; };
inline SidebarModel presetSidebar(const std::wstring& list, std::wstring selected, bool prefix, const int* revealId=nullptr, const std::wstring* manualDrawer=nullptr, bool factoryExpanded=true) {
 auto all=presetRows(list,true,true,{},prefix,true);
 // Resolve by host ID, never by display name or array index.
 if(revealId){
  std::vector<std::wstring> ancestors;
  for(const auto& r:all){
   if(r.kind){ ancestors.resize(static_cast<size_t>(r.depth)); ancestors.push_back(r.key); }
   else { ancestors.resize(static_cast<size_t>(r.depth)); if(r.id==*revealId && !ancestors.empty()){ selected=ancestors.back(); break; } }
  }
 }
 SidebarModel m; for(const auto& r:all) if(r.kind) m.navigation.push_back(r);
 if(std::none_of(m.navigation.begin(),m.navigation.end(),[&](const PresetRow& r){return r.key==selected;})) selected=L"F";
 // Auto-reveal a preset within its root if the external drawer is closed.
 // This keeps the selected preset visible without opening any drawer.
 if(manualDrawer||!factoryExpanded){
  std::wstring root;
  for(const auto& r:m.navigation){
   if(r.depth==0)root=r.key;
   if(r.key==selected){if((root==L"F"&&!factoryExpanded)||(root!=L"F"&&manualDrawer&&root!=*manualDrawer))selected=root;break;}
  }
 }
 m.selected=selected; bool collecting=false; int depth=0;
 for(const auto& r:all){if(r.kind&&r.key==selected){collecting=true;depth=r.depth;continue;} // Any row at the selected depth or above ends its subtree, including a direct preset sibling.
  if(collecting&&r.depth<=depth)break; if(collecting&&!r.kind)m.content.push_back(r);}
 return m;
}

// Both roots are reserved; the scroll window contains subcategories from both roots.
inline std::vector<int> presetSubnav(const std::vector<PresetRow>& nav){
 std::vector<int> result; for(int i=0;i<(int)nav.size();++i) if(nav[i].kind==3)result.push_back(i); return result;
}
inline std::vector<int> presetNavLines(const std::vector<PresetRow>& nav,int capacity,int offset){
 int factory=-1,user=-1; for(int i=0;i<(int)nav.size();++i){if(nav[i].kind==1)factory=i;else if(nav[i].kind==2)user=i;}
 std::vector<int> result; if(capacity<=0)return result;
 if(factory>=0)result.push_back(factory);
 if(capacity==1)return result;
 auto sub=presetSubnav(nav); int slots=(std::max)(0,capacity-(factory>=0?1:0)-(user>=0?1:0));
 offset=std::clamp(offset,0,(std::max)(0,(int)sub.size()-slots));
 bool userAdded=false;
 for(int j=offset;j<(int)sub.size()&&j-offset<slots;++j){int i=sub[j];if(user>=0&&!userAdded&&nav[i].key.size()&&nav[i].key.front()==L'U'){result.push_back(user);userAdded=true;}result.push_back(i);}
 if(user>=0&&!userAdded)result.push_back(user);return result;
}

// Drawers are view state only. Navigation indexes always refer to the full model.
inline bool presetRoot(const PresetRow& row){return row.depth==0&&row.kind!=0;}
inline int presetRootIndex(const std::vector<PresetRow>& nav,int index){
 if(index<0||index>=static_cast<int>(nav.size()))return -1;
 while(index>0&&!presetRoot(nav[index]))--index;
 return presetRoot(nav[index])?index:-1;
}
inline bool presetHasChildren(const std::vector<PresetRow>& nav,int i){return i>=0&&i+1<static_cast<int>(nav.size())&&nav[i+1].depth>nav[i].depth;}
inline int presetFindNav(const std::vector<PresetRow>& nav,const std::wstring& key){for(int i=0;i<static_cast<int>(nav.size());++i)if(nav[i].key==key)return i;return -1;}
// Factory has independent manual expansion. At most one additional drawer is open,
// and only an explicit click may change it from closed to open.
inline bool presetDrawerExpanded(const PresetRow& row,const std::wstring& drawer,bool factoryExpanded=true){return (row.kind==1&&factoryExpanded)||(!drawer.empty()&&row.key==drawer);}
inline std::vector<int> presetDrawerLines(const std::vector<PresetRow>& nav,const std::wstring& drawer,bool factoryExpanded=true){
 std::vector<int> lines;bool expanded=false;
 for(int i=0;i<static_cast<int>(nav.size());++i){if(presetRoot(nav[i])){expanded=presetDrawerExpanded(nav[i],drawer,factoryExpanded);lines.push_back(i);}else if(expanded)lines.push_back(i);}
 return lines;
}
inline int presetNavLimit(int count,int capacity){return (std::max)(0,count-(std::max)(0,capacity));}
inline int presetNavReveal(int index,int offset,int count,int capacity){
 const int limit=presetNavLimit(count,capacity);offset=std::clamp(offset,0,limit);if(index<0||index>=count||capacity<=0)return offset;
 if(index<offset)return index;if(index-offset>=capacity)return (std::min)(limit,index-capacity+1);return offset;
}
struct PresetScrollGeometry {float thumb=0,position=0;};
inline PresetScrollGeometry presetScrollGeometry(float track,int count,int capacity,int offset){
 if(!std::isfinite(track)||track<=0||count<=0||capacity<=0)return {};
 const int limit=presetNavLimit(count,capacity);if(!limit)return {track,0};
 const float thumb=(std::min)(track,(std::max)(12.f,track*(static_cast<float>(capacity)/count)));
 return {thumb,(track-thumb)*(static_cast<float>(std::clamp(offset,0,limit))/limit)};
}
inline int presetDragOffset(float position,float grab,float track,float thumb,int limit,int current){
 if(limit<=0)return 0; const float travel=track-thumb;if(!std::isfinite(position)||!std::isfinite(grab)||!std::isfinite(travel)||travel<=0)return std::clamp(current,0,limit);
 return static_cast<int>(std::lround(std::clamp((position-grab)/travel,0.f,1.f)*static_cast<double>(limit)));
}
// Refreshes may close a removed/empty drawer, never open one.
inline std::wstring presetResolveDrawer(const std::vector<PresetRow>& nav,const std::wstring& current){
 const int i=presetFindNav(nav,current);
 return i>=0&&presetRoot(nav[i])&&nav[i].kind!=1&&presetHasChildren(nav,i)?current:L"";
}
inline std::wstring presetToggleDrawer(const std::vector<PresetRow>& nav,const std::wstring& current,int index){
 if(index<0||index>=static_cast<int>(nav.size())||!presetRoot(nav[index])||nav[index].kind==1||!presetHasChildren(nav,index))return current;
 return current==nav[index].key?L"":nav[index].key;
}

// Synthetic All keys are disjoint from real keys (F/U/B + encoded names).
inline const std::wstring& presetFactoryAllKey(){static const std::wstring key=L"F@all";return key;}
inline std::wstring presetAllKey(const std::wstring& root){return root==L"F"?presetFactoryAllKey():L"@all:"+root;}
inline std::wstring presetContentKey(const std::wstring& key){if(key==presetFactoryAllKey())return L"F";if(key.compare(0,5,L"@all:")==0)return key.substr(5);return key;}
inline bool presetIsFactoryKey(const std::wstring& key){return !key.empty()&&key.front()==L'F';}
inline bool presetContainsChoice(const SidebarModel& model,int id){return std::any_of(model.content.begin(),model.content.end(),[id](const PresetRow& p){return p.id==id;});}
// Same geometry is used to paint the arrow and to classify clicks.
inline float presetDrawerSplit(float left,float right){return left+(right-left)*0.8f;}
inline bool presetDrawerArrowHit(float x,float left,float right){return std::isfinite(x)&&std::isfinite(left)&&std::isfinite(right)&&right>left&&x>=presetDrawerSplit(left,right)&&x<right;}
inline SidebarModel presetBrowserView(const std::wstring& list,const std::wstring& selected,bool prefix,const int* followId,const std::wstring& drawer,bool factoryExpanded,bool initial){
 // A manual drawer collapse never changes the content being browsed.
 auto model=presetSidebar(list,presetContentKey(selected),prefix);
 if(followId&&(initial||!presetContainsChoice(model,*followId))){
  auto target=presetSidebar(list,model.selected,prefix,followId,&drawer,factoryExpanded);
  if(presetContainsChoice(target,*followId))model=std::move(target);
 }
 // Insert All directly beneath every root, including roots without categories.
 std::vector<PresetRow> nav;nav.reserve(model.navigation.size()+8);
 for(auto& row:model.navigation){
  if(presetRoot(row)){
   auto allKey=presetAllKey(row.key);
   if(model.selected==row.key)model.selected=allKey;
   nav.push_back(std::move(row));nav.push_back({L"All",0,3,std::move(allKey),1,false});
  }else{
   if(row.depth==1&&row.name==L"All")row.name=L"All (category)";
   nav.push_back(std::move(row));
  }
 }
 model.navigation=std::move(nav);
 return model;
}
