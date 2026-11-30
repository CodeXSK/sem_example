#pragma once
#include "mp_sdk_gui2.h"
#include <cstring>
#include <string>
#include <initializer_list>
#include <utility>
#include <cstdint>

// SDK VariableFromRaw<T> copies size bytes into T even in release builds.
// Validate the transport before invoking it, and normalize alignment/booleans.
template<class Base> class CheckedGuiPins : public Base {
public:
 int32_t MP_STDCALL setPin(int32_t id,int32_t voice,int32_t size,const void* data) override {
  auto* p=this->getPin(id);
  if(!p||voice!=0||size<0||(size>0&&!data))return gmpi::MP_FAIL;
  switch(p->getDatatype()){
   case gmpi::MP_INT32: {int32_t v{};if(size!=sizeof(v))return gmpi::MP_FAIL;std::memcpy(&v,data,sizeof(v));return Base::setPin(id,voice,size,&v);}
   case gmpi::MP_FLOAT32: {float v{};if(size!=sizeof(v))return gmpi::MP_FAIL;std::memcpy(&v,data,sizeof(v));return Base::setPin(id,voice,size,&v);}
   case gmpi::MP_BOOL: {bool v=false;if(size==1){unsigned char n;std::memcpy(&n,data,1);v=n!=0;}else if(size==4){int32_t n;std::memcpy(&n,data,4);v=n!=0;}else return gmpi::MP_FAIL;return Base::setPin(id,voice,sizeof(v),&v);}
   case gmpi::MP_STRING: {
    if(size%sizeof(wchar_t)!=0||static_cast<size_t>(size)>4u*1024u*1024u*sizeof(wchar_t))return gmpi::MP_FAIL;
    if(size==0){const wchar_t empty=0;return Base::setPin(id,voice,0,&empty);}
    std::wstring s(static_cast<size_t>(size)/sizeof(wchar_t),L'\0');std::memcpy(&s[0],data,size);return Base::setPin(id,voice,size,s.data());
   }
   default:return gmpi::MP_FAIL;
  }
 }
 int32_t MP_STDCALL notifyPin(int32_t id,int32_t voice) override {
  if(voice!=0||!this->getPin(id))return gmpi::MP_FAIL;
  return Base::notifyPin(id,voice);
 }
};
// GUI string properties are editable in the SynthEdit property pane.
// Legacy/blank/invalid values keep the original integer pin semantics.
inline std::wstring settingToken(const std::wstring& value){
 const auto first=value.find_first_not_of(L" \t\r\n");if(first==std::wstring::npos||value.size()>128)return {};
 auto s=value.substr(first,value.find_last_not_of(L" \t\r\n")-first+1);for(auto& c:s)if(c>=L'A'&&c<=L'Z')c+=L'a'-L'A';return s;
}
inline int namedSetting(const std::wstring& value,int legacy,std::initializer_list<std::pair<const wchar_t*,int>> options){
 const auto s=settingToken(value);for(const auto& item:options)if(s==item.first)return item.second;return legacy;
}
inline int directionSetting(const std::wstring& value,int legacy){
 return namedSetting(value,legacy>=0&&legacy<=3?legacy:0,{{L"down",0},{L"up",1},{L"left",2},{L"right",3},{L"0",0},{L"1",1},{L"2",2},{L"3",3}});
}
inline int countSetting(const std::wstring& value,int legacy){
 const auto s=settingToken(value);if(s==L"auto")return 0;if(s.empty())return legacy;int result=0;
 for(auto c:s){if(c<L'0'||c>L'9'||result>6553)return legacy;result=result*10+int(c-L'0');if(result>65536)return legacy;}return result;
}
