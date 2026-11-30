// SDK integration test: real Toggle module, simulated GUI host pin routing.
#include "../ModernDropdownGui.cpp"
#include <cassert>
#include <limits>
struct TestHost final : gmpi::IMpUserInterfaceHost2, gmpi_gui::IMpGraphicsHost {
 ModernDropdownGui* module=nullptr; bool capture=false; int selected=-1; bool shown=false; int changes=0;

 int32_t MP_STDCALL queryInterface(const gmpi::MpGuid& iid,void** out) override { *out=nullptr; if(iid==MP_IID_UI_HOST2||iid==MP_IID_UNKNOWN){*out=static_cast<IMpUserInterfaceHost2*>(this);return MP_OK;} if(iid==SE_IID_GRAPHICS_HOST){*out=static_cast<IMpGraphicsHost*>(this);return MP_OK;}return MP_NOSUPPORT; }
 int32_t MP_STDCALL addRef() override {return 1;}
 int32_t MP_STDCALL release() override {return 1;}
 template<class T> void update(int pin,T v){assert(module->setPin(pin,0,sizeof(v),&v)==MP_OK);assert(module->notifyPin(pin,0)==MP_OK);}
 void list(const std::wstring& s){assert(module->setPin(1,0,static_cast<int>(s.size()*sizeof(wchar_t)),s.data())==MP_OK);assert(module->notifyPin(1,0)==MP_OK);}
 int32_t MP_STDCALL pinTransmit(int32_t pin,int32_t size,const void* data,int32_t voice) override {
  assert(voice==0);if(pin==0){assert(size==sizeof(int));selected=*static_cast<const int*>(data);++changes;update(pin,selected);}else if(pin==4){assert(size==sizeof(bool));shown=*static_cast<const bool*>(data);update(pin,shown);}else assert(false);return MP_OK;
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
 TestHost h;ModernDropdownGui m;h.module=&m;assert(m.setHost(static_cast<IMpUserInterfaceHost2*>(&h))==MP_OK);
 h.update(2,true);h.update(3,false);h.update(4,false);h.update(5,false);h.update(6,true);h.update(7,true);h.update(8,0);h.update(11,28.f);h.update(12,150.f);h.update(17,28.f);h.update(18,150.f);
 h.list(L"LowPass=7,HighPass=11,BPass=99");h.update(0,7);assert(m.initialize()==MP_OK);assert(m.arrange({0,0,180,180})==MP_OK);
 const auto left=GG_POINTER_FLAG_FIRSTBUTTON;
 assert(m.hitTest({20,60})==MP_UNHANDLED);m.onPointerDown(left,{20,10});assert(h.shown);m.onPointerDown(left,{20,70});assert(h.selected==11&&!h.shown);assert(h.changes==1);
 m.onPointerDown(left,{20,10});h.update(5,true);m.onPointerDown(left,{20,100});assert(h.selected==99&&h.shown);h.update(0,7);assert(h.shown);
 h.update(3,true);m.onPointerDown(left,{20,70});assert(h.changes==2&&h.shown);h.update(3,false);h.update(4,false);h.update(7,false);assert(m.hitTest({10,10})==MP_UNHANDLED);
 h.update(4,true);h.list(L"A=1,B=1,----,C=4");m.onPointerDown(left,{20,10});assert(h.changes==2);m.onPointerDown(left,{20,95});assert(h.selected==4&&h.shown);
 h.update(9,1);h.list(L"A=0,B,C,D,E,F,G,H,I,J");h.update(0,0);m.onPointerDown(left,{80,173});assert(h.capture);m.onPointerMove(left,{170,173});m.onPointerUp(left,{170,173});assert(!h.capture);m.onPointerDown(left,{20,12});assert(h.selected==9);
}
