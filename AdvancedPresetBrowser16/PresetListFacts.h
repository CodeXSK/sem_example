#pragma once
#include "PresetRows.h"
#include "PresetDisplay.h"
#include <optional>
#include <cstddef>

// The host's numeric Choice is a list index, not a persistent preset identity.
// Track the unfiltered label and native submenu path for that index. Never write
// Choice from this observer. Ambiguous IDs are not resolved by guessing.
struct PresetListFacts {
 std::optional<std::wstring> choiceIdentity;
 std::optional<int> initId;
 std::optional<std::wstring> choiceName;
};
inline PresetListFacts presetListFacts(const std::wstring& list,int choiceId){
 std::vector<enum_entry> entries;
 if(!parsePresetInput(list,entries))return {};
 PresetListFacts result;
 std::vector<std::wstring> path;
 size_t choiceMatches=0, initMatches=0, decoratedMatches=0;
 std::optional<int> candidate, decoratedCandidate;
 for(const auto& e:entries){
  switch(e.getType()){
  case enum_entry_type::SubMenu:
   if(path.size()>=32)return {};
   path.push_back(e.text.substr(4));break;
  case enum_entry_type::SubMenuEnd:if(!path.empty())path.pop_back();break;
  case enum_entry_type::Normal:
   if(choiceId>=0&&e.value==choiceId){
    ++choiceMatches;
    if(choiceMatches==1){
     std::wstring key;
     // Count/length encoding avoids collisions across names or paths.
     const size_t start=!path.empty()&&(path[0]==L"Other"||path[0]==L"Factory")?1:0;
     key=std::to_wstring(path.size()-start)+L":";
     for(size_t i=start;i<path.size();++i)key+=presetKeyPart(path[i]);
     key+=presetKeyPart(e.text);
     result.choiceIdentity=std::move(key);
     result.choiceName=e.text;
    }
   }
   // Prefer exact, direct Factory Init. A unique emoji-decorated equivalent
   // is a fallback. Never use a User/bank Init, substring, or assumed ID.
   if(path.empty()||(path.size()==1&&(path[0]==L"Other"||path[0]==L"Factory"))){
    if(e.text==L"-Init-"){++initMatches;candidate=e.value;}
    else if(e.text.size()>=6&&e.text.find(L"-Init-")!=std::wstring::npos&&presetDisplayLabel(e.text)==L"-Init-"){++decoratedMatches;decoratedCandidate=e.value;}
   }
   break;
  default:break;
  }
 }
 if(choiceMatches!=1){result.choiceIdentity.reset();result.choiceName.reset();}
 if(initMatches==0&&decoratedMatches==1){initMatches=1;candidate=decoratedCandidate;}
 if(initMatches==1&&candidate&&*candidate>=0){
  size_t matches=0;
  for(const auto& e:entries)if(e.getType()==enum_entry_type::Normal&&e.value==*candidate)++matches;
  if(matches==1)result.initId=candidate;
 }
 return result;
}
