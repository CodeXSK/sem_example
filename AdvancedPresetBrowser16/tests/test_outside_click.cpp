// SDK integration test: real dropdown module, simulated GUI host pin routing.
#include "../AdvancedPresetBrowserGui.cpp"
#include <cassert>
#include <limits>
struct TestHost final : gmpi::IMpUserInterfaceHost2, gmpi_gui::IMpGraphicsHost {
 AdvancedPresetBrowserGui* module=nullptr; OutsideClickLayerGui* layer=nullptr; bool openState=false; bool layerHost=false; TestHost* menuHost=nullptr; bool allowCapture=true; bool partialCapture=false; int dismissEvents=0; bool capture=false; int selected=-1; bool shown=false; int changes=0;

 int32_t MP_STDCALL queryInterface(const gmpi::MpGuid& iid,void** out) override { *out=nullptr; if(iid==MP_IID_UI_HOST2||iid==MP_IID_UNKNOWN){*out=static_cast<IMpUserInterfaceHost2*>(this);return MP_OK;} if(iid==SE_IID_GRAPHICS_HOST){*out=static_cast<IMpGraphicsHost*>(this);return MP_OK;}return MP_NOSUPPORT; }
 int32_t MP_STDCALL addRef() override {return 1;}
 int32_t MP_STDCALL release() override {return 1;}
 template<class T> void update(int pin,T v){auto* target=layerHost?static_cast<MpGuiGfxBase*>(layer):static_cast<MpGuiGfxBase*>(module);assert(target->setPin(pin,0,sizeof(v),&v)==MP_OK);assert(target->notifyPin(pin,0)==MP_OK);}
 void list(const std::wstring& s){assert(module->setPin(1,0,static_cast<int>(s.size()*sizeof(wchar_t)),s.data())==MP_OK);assert(module->notifyPin(1,0)==MP_OK);}
 int32_t MP_STDCALL pinTransmit(int32_t pin,int32_t size,const void* data,int32_t voice) override {
  assert(voice==0);if(layerHost){assert(pin==1&&size==sizeof(bool));++dismissEvents;menuHost->update(49,*static_cast<const bool*>(data));return MP_OK;}if(pin==0){assert(size==sizeof(int));selected=*static_cast<const int*>(data);++changes;update(pin,selected);}else if(pin==18){assert(size==sizeof(bool));shown=*static_cast<const bool*>(data);update(pin,shown);}else if(pin==20){update(pin,*static_cast<const bool*>(data));}else if(pin==48){assert(size==sizeof(bool));openState=*static_cast<const bool*>(data);if(layer){assert(layer->setPin(0,0,sizeof(bool),&openState)==MP_OK);assert(layer->notifyPin(0,0)==MP_OK);}}else assert(false);return MP_OK;
 }
 int32_t MP_STDCALL GetDrawingFactory(GmpiDrawing_API::IMpFactory**) override{return MP_NOSUPPORT;}
 void MP_STDCALL invalidateRect(const GmpiDrawing_API::MP1_RECT*) override{}
 void MP_STDCALL invalidateMeasure() override{}
 int32_t MP_STDCALL setCapture() override{if(!allowCapture){capture=partialCapture;return MP_FAIL;}capture=true;return MP_OK;}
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
 TestHost h, overlayHost; AdvancedPresetBrowserGui m; OutsideClickLayerGui overlay;
 h.module=&m;h.layer=&overlay;overlayHost.layer=&overlay;overlayHost.layerHost=true;overlayHost.menuHost=&h;
 assert(m.setHost(static_cast<IMpUserInterfaceHost2*>(&h))==MP_OK);
 assert(overlay.setHost(static_cast<IMpUserInterfaceHost2*>(&overlayHost))==MP_OK);
 assert(overlay.initialize()==MP_OK);assert(overlay.arrange({0,0,1000,600})==MP_OK);
 h.update(2,true);h.update(3,false);h.update(42,1.f);h.update(43,140.f);h.update(44,28.f);h.update(4,28.f);h.update(7,180.f);h.update(21,140.f);h.update(19,true);h.update(20,true);
 h.list(L"A=7,B=11,C=99");h.update(0,7);h.update(18,false);h.update(49,false);
 assert(m.initialize()==MP_OK);assert(m.arrange({0,0,800,400})==MP_OK);
 const auto left=GG_POINTER_FLAG_FIRSTBUTTON;
 assert(!h.openState&&overlay.hitTest({900,500})==MP_UNHANDLED);
 // Show pin / external toggle. Opening does not count as dismissal.
 h.update(18,true);assert(h.openState&&overlay.hitTest({900,500})==MP_OK);
 h.update(49,false);assert(h.openState); // duplicate/stale notification
 overlay.onPointerDown(left,{900,500});assert(overlayHost.capture&&h.openState);
 overlay.onPointerUp(0,{900,500});assert(!overlayHost.capture&&!h.openState&&overlayHost.dismissEvents==1);
 assert(overlay.hitTest({900,500})==MP_UNHANDLED);assert(h.changes==0);
 // The next actual click also dismisses (both edges of a boolean token).
 h.update(18,true);h.update(0,11);assert(h.openState);
 overlay.onPointerDown(left,{900,500});overlay.onPointerUp(0,{900,500});
 assert(!h.openState&&overlayHost.dismissEvents==2);
 // External closure cancels capture, and a late up does not dismiss a new opening.
 h.update(18,true);overlay.onPointerDown(left,{900,500});assert(overlayHost.capture);
 h.update(18,false);assert(!overlayHost.capture);h.update(18,true);
 overlay.onPointerUp(0,{900,500});assert(h.openState&&overlayHost.dismissEvents==2);
 // Non-left presses and out-of-area coordinates do not dismiss.
 overlay.onPointerDown(0,{900,500});overlay.onPointerUp(0,{900,500});
 overlay.onPointerDown(left,{1100,500});assert(h.openState&&overlayHost.dismissEvents==2);
 // Lost capture must not produce a stale dismissal.
 overlay.onPointerDown(left,{900,500});overlayHost.capture=false;
 overlay.onPointerMove(0,{900,500});overlay.onPointerUp(0,{900,500});assert(h.openState);
 // Capture unavailable: immediate dismissal, no dangling state.
 overlayHost.allowCapture=false;overlayHost.partialCapture=true;overlay.onPointerDown(left,{900,500});assert(!h.openState&&overlayHost.dismissEvents==3&&!overlayHost.capture);

 h.update(20,false);h.update(18,true);m.onPointerDown(left,{170,104});assert(!h.openState&&h.selected==99);
 assert(overlay.hitTest({900,500})==MP_UNHANDLED&&overlayHost.dismissEvents==3);
}
