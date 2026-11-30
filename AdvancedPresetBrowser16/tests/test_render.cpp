// SDK integration test: real dropdown module, simulated GUI host pin routing.
#include "../AdvancedPresetBrowserGui.cpp"
#include <cassert>
#include "FakeRendering.h"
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
 TestHost h; AdvancedPresetBrowserGui m; h.module=&m; assert(m.setHost(static_cast<IMpUserInterfaceHost2*>(&h))==MP_OK);
 // No initial default pin events; XML defaults must be usable immediately.
 h.list(L"-Init-=7,Second=11,Third=99");h.update(0,7);assert(m.initialize()==MP_OK);
 MP1_SIZE size{};assert(m.measure({0,0},&size)==MP_OK&&size.width>100&&size.height>30);
 assert(m.arrange({0,0,800,400})==MP_OK);
 h.update(42,1.f);h.update(43,140.f);
 for(int dir=0;dir<4;++dir){
 h.update(41,float(dir));h.update(18,false);
 {FakeContext c;assert(m.OnRender(&c)==MP_OK);assert(c.fills>0&&c.texts>0&&c.visible>0);c.check();}
 h.update(18,true);
 {FakeContext c;assert(m.OnRender(&c)==MP_OK);assert(c.fills>0&&c.texts>=3&&c.visible>0);c.check();}
 {FakeContext c;c.factory.missing=true;assert(m.OnRender(&c)==MP_OK);assert(c.fills>0&&c.texts==0&&c.visible>0);c.check();}
 {FakeContext c;c.factory.failArial=true;assert(m.OnRender(&c)==MP_OK);assert(c.fills>0&&c.texts>0);c.check();}
 {FakeContext c;c.noFactory=true;assert(m.OnRender(&c)==MP_OK);assert(c.fills>0&&c.texts==0);c.check();}
 for(int bad=0;bad<20;++bad){FakeContext c;c.failBrush=bad;assert(m.OnRender(&c)==MP_OK);assert(c.visible>0);c.check();}
 h.update(15,0.f);{FakeContext c;assert(m.OnRender(&c)==MP_OK);assert(c.visible==0);c.check();}h.update(15,1.f);
 }
 assert(m.OnRender(nullptr)==MP_OK);
}
