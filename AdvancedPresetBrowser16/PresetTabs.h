#pragma once
#include "PresetRows.h"
struct PresetTabs {
 bool hasUser=false, userSelected=false;
 std::vector<PresetRow> content;
};
inline PresetTabs presetTabs(const std::wstring& list,bool userSelected,const std::set<std::wstring>& opened={},bool prefixCategories=false){
 auto all=presetRows(list,true,true,opened,prefixCategories);
 PresetTabs result;
 for(const auto& row:all) if(row.kind==2) result.hasUser=true;
 result.userSelected=userSelected&&result.hasUser;
 bool user=false;
 for(const auto& row:all){
  if(row.kind==1||row.kind==2){user=row.kind==2;continue;}
  if(user==result.userSelected) result.content.push_back(row);
 }
 return result;
}
