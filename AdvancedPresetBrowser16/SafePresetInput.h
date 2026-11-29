#pragma once
#include "it_enum_list.h"
#include <cstdint>
#include <limits>
#include <cwchar>
#include <cwctype>
#include <cerrno>
#include <vector>
// Match SDK comma/equals and implicit ID conventions, but never overflow int.
inline bool parsePresetInput(const std::wstring& list, std::vector<enum_entry>& out) {
 constexpr size_t maxChars=4*1024*1024, maxEntries=65536;
 out.clear(); if(list.size()>maxChars) return false;
 auto number=[](const std::wstring& s,int64_t& v,bool& numeric){wchar_t* end=nullptr; errno=0; auto n=std::wcstoll(s.c_str(),&end,10); numeric=end!=s.c_str(); if(!numeric){v=0;return true;} if(errno==ERANGE||n<INT32_MIN||n>INT32_MAX)return false;v=n;return true;};
 if(list.compare(0,5,L"range")==0){
  if(list.size()<7||list[5]!=L' ')return false; auto comma=list.find(L',',6); if(comma==std::wstring::npos)return false;
  int64_t lo,hi;bool a,b; if(!number(list.substr(6,comma-6),lo,a)||!number(list.substr(comma+1),hi,b)||!a||!b||hi<lo||hi-lo+1>static_cast<int64_t>(maxEntries))return false;
  for(auto n=lo;n<=hi;++n)out.push_back({static_cast<int>(out.size()),static_cast<int>(n),std::to_wstring(n)});return true;
 }
 int64_t id=-1; size_t pos=0;
 while(pos<list.size()){
  if(out.size()>=maxEntries)return false;
  auto end=list.find(L',',pos);if(end==std::wstring::npos)end=list.size();auto label=list.substr(pos,end-pos);pos=end+1;++id;
  auto eq=label.find(L'=');if(eq!=std::wstring::npos){bool numeric; if(!number(label.substr(eq+1),id,numeric))return false; label.resize(eq);}
  if(id<INT32_MIN||id>INT32_MAX)return false;
  size_t a=0,b=label.size();while(a<b&&std::iswspace(label[a]))++a;while(b>a&&std::iswspace(label[b-1]))--b;
  out.push_back({static_cast<int>(out.size()),static_cast<int>(id),label.substr(a,b-a)});
 }
 return true;
}
// UTF-16 (Windows) and UTF-32 (macOS/Linux), independent of process locale.
inline std::string presetUtf8(const std::wstring& s){std::string r; for(size_t i=0;i<s.size();++i){uint32_t c=static_cast<uint32_t>(s[i]); if(sizeof(wchar_t)==2&&c>=0xd800&&c<=0xdbff&&i+1<s.size()){uint32_t d=static_cast<uint32_t>(s[i+1]);if(d>=0xdc00&&d<=0xdfff){c=0x10000+((c-0xd800)<<10)+(d-0xdc00);++i;}} if(c==0||c>0x10ffff||(c>=0xd800&&c<=0xdfff))c=0xfffd; if(c<0x80)r+=static_cast<char>(c);else if(c<0x800){r+=static_cast<char>(0xc0|(c>>6));r+=static_cast<char>(0x80|(c&63));}else if(c<0x10000){r+=static_cast<char>(0xe0|(c>>12));r+=static_cast<char>(0x80|((c>>6)&63));r+=static_cast<char>(0x80|(c&63));}else{r+=static_cast<char>(0xf0|(c>>18));r+=static_cast<char>(0x80|((c>>12)&63));r+=static_cast<char>(0x80|((c>>6)&63));r+=static_cast<char>(0x80|(c&63));}}return r;}
