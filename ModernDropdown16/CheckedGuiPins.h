#pragma once
#include "mp_sdk_gui2.h"
#include <cstring>
#include <string>
#include <initializer_list>
#include <utility>
#include <cstdint>
#include <cmath>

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
// Numeric GUI properties use FloatGuiPin for editor visibility, but are discrete.
inline int numericSetting(float value, int maximum) noexcept {
 if(!std::isfinite(value)||value<0.0f||value>static_cast<float>(maximum))return 0;
 return static_cast<int>(std::floor(static_cast<double>(value)+0.5));
}
inline float headerAlpha(float value) noexcept {
 return !std::isfinite(value)?1.f:value<0.f?0.f:value>1.f?1.f:value;
}
