// SDK integration test: real Toggle module, simulated GUI host pin routing.
#include "../AdvancedPresetBrowserGui.cpp"
#include <cassert>
#include <limits>
struct TestHost final : gmpi::IMpUserInterfaceHost2 {
 PresetBrowserToggleGui* module=nullptr;
 float button=0.f; bool shown=false; int sends[2]={};
 int32_t MP_STDCALL queryInterface(const gmpi::MpGuid& iid,void** out) override { *out=nullptr; if(iid==MP_IID_UI_HOST2||iid==MP_IID_UNKNOWN){*out=static_cast<IMpUserInterfaceHost2*>(this);return MP_OK;}return MP_NOSUPPORT; }
 int32_t MP_STDCALL addRef() override {return 1;}
 int32_t MP_STDCALL release() override {return 1;}
 template<class T> void update(int pin,T v){assert(module->setPin(pin,0,sizeof(v),&v)==MP_OK);assert(module->notifyPin(pin,0)==MP_OK);}
 int32_t MP_STDCALL pinTransmit(int32_t pin,int32_t size,const void* data,int32_t voice) override {
  assert(voice==0 && pin>=0 && pin<=1); ++sends[pin];assert(sends[pin]<100);
  if(pin==0){assert(size==sizeof(float));button=*static_cast<const float*>(data);update(pin,button);}
  else {assert(size==sizeof(bool));shown=*static_cast<const bool*>(data);update(pin,shown);}
  return MP_OK;
 }
 int32_t MP_STDCALL createPinIterator(gmpi::IMpPinIterator**) override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL getHandle(int32_t&) override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL sendMessageToAudio(int32_t,int32_t,const void*) override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL ClearResourceUris() override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL RegisterResourceUri(const char*,const char*,gmpi::IString*) override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL OpenUri(const char*,gmpi::IProtectedFile2**) override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL FindResourceU(const char*,const char*,gmpi::IString*) override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL LoadPresetFile_DEPRECATED(const char*) override{return MP_NOSUPPORT;}
};
int main(){
 for(int initial=0;initial<8;++initial){
  TestHost host; PresetBrowserToggleGui toggle; host.module=&toggle; assert(toggle.setHost(&host)==MP_OK);
  // Simulate any combination of stale initial pin values and an echo from the connection.
  host.button=(initial&1)?1.f:0.f;host.shown=(initial&2)!=0;
  host.update(0,host.button);host.update(1,host.shown);host.update(2,(initial&4)!=0);
  assert(host.sends[0]==0&&host.sends[1]==0);
  assert(toggle.initialize()==MP_OK);assert(host.button==0.f&&!host.shown);assert(host.sends[0]==1&&host.sends[1]==1);
  // Initial held/stale input and duplicate notifications do not toggle.
  if(initial&4)host.update(2,true);
  host.update(2,false);assert(!host.shown);
  host.update(2,true);host.update(2,true);assert(!host.shown);
  host.update(2,false);assert(host.shown&&host.button==1.f);
  host.update(2,false);assert(host.shown);
  host.update(2,true);host.update(2,false);assert(!host.shown&&host.button==0.f);
  host.update(2,true);host.update(2,false);assert(host.shown);
  host.shown=false;host.update(1,false);assert(host.button==0.f);
  host.button=1.f;host.update(0,1.f);assert(host.shown);
  host.button=0.f;host.update(0,0.f);assert(!host.shown);
  host.update(0,std::numeric_limits<float>::quiet_NaN());assert(host.button==0.f&&!host.shown);
 }
}
