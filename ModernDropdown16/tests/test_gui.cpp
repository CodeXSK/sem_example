// SDK integration test: real dropdown module, simulated GUI host pin routing.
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
 // Upward direction: header stays at the bottom, only it is clickable when closed.
 h.update(4,false);h.update(7,true);h.update(38,1);h.update(9,0);h.update(5,false);h.list(L"A=7,B=11,C=99");h.update(0,7);
 assert(m.hitTest({20,10})==MP_UNHANDLED);assert(m.hitTest({20,165})==MP_OK);
 m.onPointerDown(left,{20,165});assert(h.shown);m.onPointerDown(left,{20,48});assert(h.selected==11&&!h.shown);
 // Upward scroll track stays above the bottom header and supports dragging.
 h.update(5,true);h.update(9,1);h.list(L"A=0,B,C,D,E,F,G,H,I,J");h.update(0,0);m.onPointerDown(left,{20,165});assert(h.shown);
 m.onPointerDown(left,{80,141});assert(h.capture);m.onPointerMove(left,{170,141});m.onPointerUp(left,{170,141});assert(!h.capture);m.onPointerDown(left,{20,12});assert(h.selected==9&&h.shown);
 h.update(38,0);assert(m.hitTest({20,10})==MP_OK);
 // Side directions, actual pin routing, clicks, both scrollbar axes and hidden hit areas.
 assert(m.arrange({0,0,420,180})==MP_OK);h.update(18,150.f);
 for(int dir:{2,3}){
  h.update(4,false);h.update(38,dir);h.update(9,0);h.update(10,1);h.update(8,1);h.update(5,false);
  h.list(L"A=7,B=11,C=99");h.update(0,7);
  float hx=dir==2?280.f:10.f, px=dir==2?20.f:170.f;
  assert(m.hitTest({px,10})==MP_UNHANDLED);assert(m.hitTest({hx,10})==MP_OK);
  m.onPointerDown(left,{hx,10});assert(h.shown);m.onPointerDown(left,{px,48});assert(h.selected==11&&!h.shown);
  h.update(5,true);h.list(L"A=0,B,C,D,E,F,G,H,I,J");h.update(0,0);m.onPointerDown(left,{hx,10});assert(h.shown);
  float sx=dir==2?263.f:413.f;
  m.onPointerDown(left,{sx,80});assert(h.capture);m.onPointerMove(left,{sx,175});m.onPointerUp(left,{sx,175});assert(!h.capture);
  m.onPointerDown(left,{px,160});assert(h.selected==9&&h.shown);
  h.update(8,0);h.update(9,1);h.update(10,0);h.update(0,0);
  float tx=dir==2?130.f:280.f, end=dir==2?267.f:419.f;
  m.onPointerDown(left,{tx,173});assert(h.capture);m.onPointerMove(left,{end,173});m.onPointerUp(left,{end,173});assert(!h.capture);m.onPointerDown(left,{px,12});assert(h.selected==9&&h.shown);
  h.update(4,false);h.update(7,false);assert(m.hitTest({hx,10})==MP_UNHANDLED);h.update(7,true);
 }


 // Invalid wire payloads, unaligned data and property settings.
 auto setting=[&](int pin,const std::wstring& text){assert(m.setPin(pin,0,static_cast<int>(text.size()*sizeof(wchar_t)),text.data())==MP_OK);assert(m.notifyPin(pin,0)==MP_OK);};
 int64_t bad=0x100000001LL;int valid=1;
 assert(m.setPin(38,0,8,&bad)==MP_FAIL);
 assert(m.setPin(38,0,0,nullptr)==MP_FAIL);
 assert(m.setPin(38,0,4,nullptr)==MP_FAIL);
 assert(m.setPin(38,0,-1,&valid)==MP_FAIL);
 assert(m.setPin(38,1,4,&valid)==MP_FAIL);
 assert(m.notifyPin(38,1)==MP_FAIL);
 assert(m.setPin(999,0,4,&valid)==MP_FAIL);
 assert(m.setPin(39,0,1,&valid)==MP_FAIL);
 assert(m.setPin(4,0,2,&valid)==MP_FAIL);
 unsigned char unaligned[sizeof(int)+1]={};std::memcpy(unaligned+1,&valid,sizeof(valid));
 assert(m.setPin(38,0,sizeof(valid),unaligned+1)==MP_OK);assert(m.notifyPin(38,0)==MP_OK);
 h.update(4,false);h.update(7,true);
 assert(m.arrange({0,0,800,400})==MP_OK);
 setting(39,L"  Right ");assert(m.hitTest({10,10})==MP_OK);assert(m.hitTest({10,390})==MP_UNHANDLED);
 setting(39,L"Up");assert(m.hitTest({10,390})==MP_OK);assert(m.hitTest({10,10})==MP_UNHANDLED);
 setting(39,L"Left");assert(m.hitTest({790,10})==MP_OK);
 setting(39,L"Legacy");assert(m.hitTest({10,390})==MP_OK);
 h.update(38,0);assert(m.hitTest({10,10})==MP_OK);
 for(int j=0;j<1000;++j){assert(m.arrange({0,0,float(j%80),float(j%60)})==MP_OK);h.update(38,j%4);}
 assert(directionSetting(L"garbage",2)==2&&directionSetting(L"Legacy",99)==0);
 assert(countSetting(L"65536",0)==65536&&countSetting(L"65537",2)==2&&countSetting(L"auto",5)==0);
 setting(40,L"Rows");setting(41,L"1");setting(42,L"3");

 int32_t bool32=1;assert(m.setPin(4,0,4,&bool32)==MP_OK);assert(m.notifyPin(4,0)==MP_OK);
}
