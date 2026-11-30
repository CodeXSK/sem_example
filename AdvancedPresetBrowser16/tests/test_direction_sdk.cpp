// SDK integration test: real dropdown module, simulated GUI host pin routing.
#include "../AdvancedPresetBrowserGui.cpp"
#include <cassert>
#include <limits>
struct TestHost final : gmpi::IMpUserInterfaceHost2, gmpi_gui::IMpGraphicsHost {
 AdvancedPresetBrowserGui* module=nullptr; bool capture=false; int selected=-1; bool shown=false; int changes=0;

 int32_t MP_STDCALL queryInterface(const gmpi::MpGuid& iid,void** out) override { *out=nullptr; if(iid==MP_IID_UI_HOST2||iid==MP_IID_UNKNOWN){*out=static_cast<IMpUserInterfaceHost2*>(this);return MP_OK;} if(iid==SE_IID_GRAPHICS_HOST){*out=static_cast<IMpGraphicsHost*>(this);return MP_OK;}return MP_NOSUPPORT; }
 int32_t MP_STDCALL addRef() override {return 1;}
 int32_t MP_STDCALL release() override {return 1;}
 template<class T> void update(int pin,T v){assert(module->setPin(pin,0,sizeof(v),&v)==MP_OK);assert(module->notifyPin(pin,0)==MP_OK);}
 void list(const std::wstring& s){assert(module->setPin(1,0,static_cast<int>(s.size()*sizeof(wchar_t)),s.data())==MP_OK);assert(module->notifyPin(1,0)==MP_OK);}
 int32_t MP_STDCALL pinTransmit(int32_t pin,int32_t size,const void* data,int32_t voice) override {
  assert(voice==0);if(pin==0){assert(size==sizeof(int));selected=*static_cast<const int*>(data);++changes;update(pin,selected);}else if(pin==18){assert(size==sizeof(bool));shown=*static_cast<const bool*>(data);update(pin,shown);}else if(pin==20){update(pin,*static_cast<const bool*>(data));}else if(pin==48){assert(size==sizeof(bool));}else assert(false);return MP_OK;
 }
 int32_t MP_STDCALL GetDrawingFactory(GmpiDrawing_API::IMpFactory**) override{return MP_NOSUPPORT;}
 void MP_STDCALL invalidateRect(const GmpiDrawing_API::MP1_RECT*) override{}
 void MP_STDCALL invalidateMeasure() override{}
 int32_t MP_STDCALL setCapture() override{capture=true;return MP_OK;}
 int32_t MP_STDCALL getCapture(int32_t& v) override{v=capture;return MP_OK;}
 int32_t MP_STDCALL releaseCapture() override{capture=false;return MP_OK;}
 int32_t MP_STDCALL createPlatformMenu(GmpiDrawing_API::MP1_RECT*,gmpi_gui::IMpPlatformMenu**) override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL createPlatformTextEdit(GmpiDrawing_API::MP1_RECT*,gmpi_gui::IMpPlatformText**) override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL createOkCancelDialog(int32_t,gmpi_gui::IMpOkCancelDialog**) override{return MP_NOSUPPORT;}
 int32_t MP_STDCALL createFileDialog(int32_t,gmpi_gui::IMpFileDialog**) override{return MP_NOSUPPORT;}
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
 TestHost h;AdvancedPresetBrowserGui m;h.module=&m;assert(m.setHost(static_cast<IMpUserInterfaceHost2*>(&h))==MP_OK);
 h.update(2,true);h.update(3,false);h.update(4,28.f);h.update(7,180.f);h.update(21,140.f);h.update(18,false);h.update(19,true);h.update(20,false);h.update(42,static_cast<float>(1));h.update(43,140.f);h.update(44,28.f);
 h.list(L"-Init-=7,Second=11,Third=99");h.update(0,7);assert(m.initialize()==MP_OK);assert(m.arrange({0,0,800,400})==MP_OK);
 const auto click=GG_POINTER_FLAG_FIRSTBUTTON;
 for(int dir=0;dir<4;++dir){
  h.update(18,false);h.update(41,static_cast<float>(dir));h.update(0,7);h.update(42,static_cast<float>(1));
  const auto l=presetDirectionLayout(800,400,1,dir,140,28);
  const GmpiDrawing_API::MP1_POINT a{l.anchor.x+10,l.anchor.y+10}, b{l.panel.x+170,l.panel.y+48};
  assert(m.hitTest(a)==MP_OK&&m.hitTest(b)==MP_UNHANDLED);
  m.onPointerDown(click,a);assert(h.shown&&m.hitTest(b)==MP_OK);
  m.onPointerDown(click,b);assert(h.selected==11&&!h.shown);
  // External anchor passes clicks through; visibility pin still opens list.
  h.update(42,static_cast<float>(2));assert(m.hitTest(a)==MP_UNHANDLED);h.update(18,true);h.shown=true;assert(m.hitTest(a)==MP_UNHANDLED&&m.hitTest(b)==MP_OK);
  h.update(20,true);m.onPointerDown(click,b);assert(h.shown&&h.selected==11);h.update(20,false);
  // Overflow: horizontal scrollbar in translated panel coordinates.
  std::wstring many;for(int i=0;i<300;++i){if(i)many+=L",";many+=L"P"+std::to_wstring(i)+L"="+std::to_wstring(i);}
  h.list(many);h.update(0,0);
  GmpiDrawing_API::MP1_POINT track{l.panel.x+170,l.panel.y+l.panel.h-10};
  m.onPointerDown(click,track);assert(h.capture);m.onPointerMove(click,{l.panel.x+l.panel.w-7,track.y});m.onPointerUp(click,track);assert(!h.capture);
  h.update(18,false);assert(m.hitTest(b)==MP_UNHANDLED);h.list(L"-Init-=7,Second=11,Third=99");
 }
 h.update(42,static_cast<float>(0));h.update(41,static_cast<float>(3));h.update(18,false);assert(m.hitTest({20,20})==MP_UNHANDLED);h.update(18,true);assert(m.hitTest({20,20})==MP_OK);

 // Invalid wire payloads, unaligned data and property settings.
 int64_t bad=0x100000001LL;float valid=1.f;
 assert(m.setPin(41,0,8,&bad)==MP_FAIL);
 assert(m.setPin(41,0,0,nullptr)==MP_FAIL);
 assert(m.setPin(41,0,4,nullptr)==MP_FAIL);
 assert(m.setPin(41,0,-1,&valid)==MP_FAIL);
 assert(m.setPin(41,1,4,&valid)==MP_FAIL);
 assert(m.notifyPin(41,1)==MP_FAIL);
 assert(m.setPin(999,0,4,&valid)==MP_FAIL);
 assert(m.setPin(45,0,1,&valid)==MP_FAIL);
 assert(m.setPin(18,0,2,&valid)==MP_FAIL);
 unsigned char unaligned[sizeof(float)+1]={};std::memcpy(unaligned+1,&valid,sizeof(valid));
 assert(m.setPin(41,0,sizeof(valid),unaligned+1)==MP_OK);assert(m.notifyPin(41,0)==MP_OK);
 h.update(18,false);h.update(42,1.f);
 assert(m.arrange({0,0,800,400})==MP_OK);
 assert(m.hitTest({10,390})==MP_OK);assert(m.hitTest({10,10})==MP_UNHANDLED);
 h.update(41,2.f);assert(m.hitTest({790,10})==MP_OK);
 h.update(41,3.f);assert(m.hitTest({10,10})==MP_OK);
 h.update(41,std::numeric_limits<float>::quiet_NaN());assert(m.hitTest({10,10})==MP_OK);
 h.update(45,0.f);h.update(46,0.f);assert(m.hitTest({10,10})==MP_OK);
 h.update(45,.5f);h.update(46,1.f);
 for(int j=0;j<1000;++j){assert(m.arrange({0,0,float(j%80),float(j%60)})==MP_OK);h.update(41,float(j%4));}
 assert(numericSetting(65536.f,65536)==65536&&numericSetting(65537.f,65536)==0&&numericSetting(-1.f,3)==0);
 assert(numericSetting(1.6f,3)==2&&numericSetting(std::numeric_limits<float>::infinity(),3)==0);
 assert(headerAlpha(0.f)==0.f&&headerAlpha(.5f)==.5f&&headerAlpha(2.f)==1.f&&headerAlpha(-1.f)==0.f&&headerAlpha(std::numeric_limits<float>::quiet_NaN())==1.f);
 h.update(42,2.f);assert(m.hitTest({10,10})==MP_UNHANDLED);
 h.update(42,0.f);h.update(41,0.f);assert(m.arrange({0,0,800,400})==MP_OK);h.update(18,true);h.list(L"A=7,B=7");h.update(0,0);const int before=h.changes;m.onPointerDown(click,{170,20});assert(h.changes==before);
 int32_t bool32=1;assert(m.setPin(18,0,4,&bool32)==MP_OK);assert(m.notifyPin(18,0)==MP_OK);assert(m.hitTest({20,20})==MP_OK);

 // Arrow visibility is independent of header hit testing.
 h.update(42,1.f);h.update(41,0.f);h.update(18,false);m.arrange({0,0,800,400});h.update(50,true);assert(m.hitTest({20,10})==MP_OK);h.update(50,false);assert(m.hitTest({20,10})==MP_OK);m.onPointerDown(click,{20,10});assert(h.shown);h.update(50,true);
}
