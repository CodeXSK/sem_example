#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "mp_sdk_gui2.h"
#include "Drawing.h"
#include "SafeMenuGraphics.h"
#include "DropdownModel.h"
#include "CheckedGuiPins.h"
#include <optional>
using namespace gmpi;
using namespace gmpi_gui;
using namespace GmpiDrawing;
#include "OutsideClickLayer.h"

class ModernDropdownGui final : public CheckedGuiPins<MpGuiGfxBase> {
 IntGuiPin choice;
 BoolGuiPin menuOpen, dismissRequest, showArrow;
 bool outsideReady=false, lastDismiss=false;
 void publishOpen(){if(outsideReady&&getHost())menuOpen=showMenu.getValue();}
 void outsideDismiss(){
  const bool v=dismissRequest.getValue();
  const bool changed=v!=lastDismiss;lastDismiss=v;
  if(!outsideReady||!changed||!showMenu.getValue()||selecting)return;
  showMenu=false;onVisibility();
 }
 FloatGuiPin layoutMode, maxRows, maxColumns, direction, headerOpacity, headerBorderOpacity;
 StringGuiPin items, backgroundColor, borderColor, textColor, selectedColor, hoverColor, selectedText, headerColor, headerText, arrowColor, checkColor, scrollbarThumb, scrollbarTrack, disabledColor, groupColor, separatorColor, fontFamily;
 BoolGuiPin writable, greyed, showMenu, keepOpen, closeOnSelect, showHeader, showCheck, hideEmoji, centerText;
 FloatGuiPin rowHeight, columnWidth, fontSize, radius, opacity, backgroundOpacity, headerHeight, headerWidth;
 int effectiveDirection(){return numericSetting(direction.getValue(),3);}
 int effectiveLayout(){return numericSetting(layoutMode.getValue(),1);}
 std::vector<dropdown::Entry> entries;
 int offset=0, hovered=-1; bool headerHovered=false, dragging=false, selecting=false; float grab=0;
 dropdown::Layout geom() {const auto r=getRect();return dropdown::layout(r.getWidth(),r.getHeight(),showHeader.getValue(),headerHeight.getValue(),headerWidth.getValue(),rowHeight.getValue(),columnWidth.getValue(),numericSetting(maxRows.getValue(),65536),numericSetting(maxColumns.getValue(),65536),effectiveLayout()==0,static_cast<int>(entries.size()),offset,effectiveDirection());}
 static Rect rect(dropdown::Box b){return Rect(b.x,b.y,b.x+b.w,b.y+b.h);}
 bool editable(){return writable.getValue()&&!greyed.getValue();}
 void repaint(){if(getGuiHost())invalidateRect();}
 void stopDrag(){if(!dragging)return;dragging=false;if(getGuiHost()&&getCapture())releaseCapture();}
 void clearHover(){hovered=-1;headerHovered=false;}
 void refresh(){stopDrag();offset=geom().offset;clearHover();repaint();}
 int selectedIndex(){for(size_t i=0;i<entries.size();++i)if(entries[i].selectable()&&entries[i].id==choice.getValue())return static_cast<int>(i);return -1;}
 void reveal(){auto l=geom();offset=l.reveal(selectedIndex());}
 void onChoice(){if(!selecting)reveal();repaint();}
 void onItems(){stopDrag();entries=dropdown::parse(items.getValue());clearHover();offset=geom().offset;reveal();repaint();}
 void onVisibility(){stopDrag();clearHover();if(showMenu.getValue())reveal();repaint();publishOpen();}
 void setOpen(bool v){if(showMenu.getValue()!=v)showMenu=v;onVisibility();}
 Color tint(const StringGuiPin& p,uint32_t fallback,float multiplier=1.f){auto s=p.getValue();if(!s.empty()&&s.front()==L'#')s.erase(0,1);uint32_t val=fallback;if(s.size()==6&&s.find_first_not_of(L"0123456789abcdefABCDEF")==std::wstring::npos)val=static_cast<uint32_t>(std::stoul(s,nullptr,16));return Color(val,dropdown::bounded(opacity.getValue(),0,1,1)*multiplier);}
 std::string label(const std::wstring& s){return presetUtf8(hideEmoji.getValue()?presetDisplayLabel(s):s);}
 void setOffset(int v){auto l=geom();const int n=std::clamp(v,0,l.limit);if(n!=offset){offset=n;clearHover();repaint();}}
 void dragTo(const dropdown::Layout& l,GmpiDrawing_API::MP1_POINT p){setOffset(l.drag(l.horizontal?p.x-l.track.x:p.y-l.track.y,grab));}
 float rr(dropdown::Box b,float factor=1){return dropdown::bounded(radius.getValue(),0,1000,8)*factor>0 ? (std::min)(dropdown::bounded(radius.getValue(),0,1000,8)*factor,0.5f*(std::min)(b.w,b.h)):0.f;}
public:
 ModernDropdownGui(){
#define PIN(N,P) initializePin(N,P)
#define CB(N,P,F) initializePin(N,P,static_cast<MpGuiBaseMemberPtr2>(&ModernDropdownGui::F))
 CB(0,choice,onChoice);CB(1,items,onItems);CB(2,writable,refresh);CB(3,greyed,refresh);
 CB(4,showMenu,onVisibility);PIN(5,keepOpen);PIN(6,closeOnSelect);CB(7,showHeader,refresh);
 CB(8,layoutMode,refresh);CB(9,maxRows,refresh);CB(10,maxColumns,refresh);
 CB(11,rowHeight,refresh);CB(12,columnWidth,refresh);CB(13,fontSize,refresh);CB(14,radius,refresh);
 CB(15,opacity,refresh);CB(16,backgroundOpacity,refresh);CB(17,headerHeight,refresh);CB(18,headerWidth,refresh);
 CB(19,backgroundColor,refresh);CB(20,borderColor,refresh);CB(21,textColor,refresh);CB(22,selectedColor,refresh);CB(23,hoverColor,refresh);CB(24,selectedText,refresh);CB(25,headerColor,refresh);CB(26,headerText,refresh);CB(27,arrowColor,refresh);CB(28,checkColor,refresh);CB(29,scrollbarThumb,refresh);CB(30,scrollbarTrack,refresh);CB(31,disabledColor,refresh);CB(32,groupColor,refresh);CB(33,separatorColor,refresh);CB(34,fontFamily,refresh);CB(35,showCheck,refresh);CB(36,hideEmoji,refresh);CB(37,centerText,refresh);CB(38,direction,refresh);CB(39,headerOpacity,refresh);CB(40,headerBorderOpacity,refresh);
 PIN(41,menuOpen);CB(42,dismissRequest,outsideDismiss);CB(43,showArrow,refresh);
#undef PIN
#undef CB
  // XML defaults, even before the host sends initial pin updates.
  { const bool v=true; setPin(2,0,sizeof(v),&v); }
  { const bool v=true; setPin(6,0,sizeof(v),&v); }
  { const bool v=true; setPin(7,0,sizeof(v),&v); }
  { const float v=28.0f; setPin(11,0,sizeof(v),&v); }
  { const float v=180.0f; setPin(12,0,sizeof(v),&v); }
  { const float v=13.0f; setPin(13,0,sizeof(v),&v); }
  { const float v=8.0f; setPin(14,0,sizeof(v),&v); }
  { const float v=1.0f; setPin(15,0,sizeof(v),&v); }
  { const float v=1.0f; setPin(16,0,sizeof(v),&v); }
  { const float v=28.0f; setPin(17,0,sizeof(v),&v); }
  { const wchar_t v[]=L"17191E"; setPin(19,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"383C46"; setPin(20,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"E1E5EB"; setPin(21,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"34445B"; setPin(22,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"292E38"; setPin(23,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"E1E5EB"; setPin(24,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"22262E"; setPin(25,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"E1E5EB"; setPin(26,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"9CA9BB"; setPin(27,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"24D7F2"; setPin(28,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"24D7F2"; setPin(29,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"22262E"; setPin(30,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"777B83"; setPin(31,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"9CA9BB"; setPin(32,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"383C46"; setPin(33,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"Arial"; setPin(34,0,sizeof(v)-sizeof(wchar_t),v); }
  { const bool v=true; setPin(35,0,sizeof(v),&v); }
  { const bool v=true; setPin(36,0,sizeof(v),&v); }
  { const float v=1.0f; setPin(39,0,sizeof(v),&v); }
  { const float v=1.0f; setPin(40,0,sizeof(v),&v); }
  { const bool v=true; setPin(43,0,sizeof(v),&v); }
 }
 int32_t MP_STDCALL initialize() override {
  const auto result=MpGuiGfxBase::initialize();
  if(result==MP_OK){onItems();lastDismiss=dismissRequest.getValue();outsideReady=true;if(getHost()){if(menuOpen.getValue()==showMenu.getValue())menuOpen.sendPinUpdate();else publishOpen();}}
  return result;
 }
 int32_t MP_STDCALL measure(GmpiDrawing_API::MP1_SIZE a,GmpiDrawing_API::MP1_SIZE* out) override {
  if(!out)return MP_FAIL;
  if(!std::isfinite(a.width)||a.width<=1) a.width=180.f;
  if(!std::isfinite(a.height)||a.height<=1) a.height=160.f;
  return MpGuiGfxBase::measure(a,out);
 }
 int32_t MP_STDCALL arrange(GmpiDrawing_API::MP1_RECT r) override {stopDrag();auto result=MpGuiGfxBase::arrange(r);offset=geom().offset;reveal();clearHover();return result;}
 int32_t MP_STDCALL hitTest(GmpiDrawing_API::MP1_POINT p) override {auto l=geom();return l.header.contains(p.x,p.y)||(showMenu.getValue()&&l.panel.contains(p.x,p.y))?MP_OK:MP_UNHANDLED;}
 int32_t MP_STDCALL OnRender(GmpiDrawing_API::IMpDeviceContext* dc) override {
  if(!dc||(!showHeader.getValue()&&!showMenu.getValue()))return MP_OK;auto l=geom();SafeMenuGraphics g(dc);
  auto bg=g.CreateSolidColorBrush(tint(backgroundColor,0x17191e,dropdown::bounded(backgroundOpacity.getValue(),0,1,1)));
  auto edge=g.CreateSolidColorBrush(tint(borderColor,0x383c46));auto normal=g.CreateSolidColorBrush(tint(textColor,0xe1e5eb));auto disabled=g.CreateSolidColorBrush(tint(disabledColor,0x777b83));auto active=g.CreateSolidColorBrush(tint(selectedColor,0x34445b));auto over=g.CreateSolidColorBrush(tint(hoverColor,0x292e38));auto activeText=g.CreateSolidColorBrush(tint(selectedText,0xe1e5eb));auto head=g.CreateSolidColorBrush(headerHovered&&editable()?tint(hoverColor,0x292e38,headerAlpha(headerOpacity.getValue())):tint(headerColor,0x22262e,headerAlpha(headerOpacity.getValue())));auto headEdge=g.CreateSolidColorBrush(tint(borderColor,0x383c46,headerAlpha(headerBorderOpacity.getValue())));auto headText=g.CreateSolidColorBrush(tint(headerText,0xe1e5eb));auto arrow=g.CreateSolidColorBrush(tint(arrowColor,0x9ca9bb));auto tick=g.CreateSolidColorBrush(tint(checkColor,0x24d7f2));auto thumb=g.CreateSolidColorBrush(tint(scrollbarThumb,0x24d7f2));auto track=g.CreateSolidColorBrush(tint(scrollbarTrack,0x22262e));auto group=g.CreateSolidColorBrush(tint(groupColor,0x9ca9bb));auto line=g.CreateSolidColorBrush(tint(separatorColor,0x383c46));
  auto family=presetUtf8(fontFamily.getValue());if(family.empty())family="Arial";
  auto tf=g.menuFont(dropdown::bounded(fontSize.getValue(),6,100,13),family.c_str(),getGuiHost());
  if(tf.Get()){tf.SetParagraphAlignment(ParagraphAlignment::Center);tf.SetWordWrapping(WordWrapping::NoWrap);tf.SetTextAlignment(centerText.getValue()?TextAlignment::Center:TextAlignment::Leading);}
  const int selected=selectedIndex();
  if(l.header.w>=4&&l.header.h>=4){auto b=l.header;auto outer=RoundedRect(Rect(b.x+0.5f,b.y+0.5f,b.x+b.w-0.5f,b.y+b.h-0.5f),rr(b));if(headerAlpha(headerOpacity.getValue())>0)g.FillRoundedRectangle(outer,head);if(headerAlpha(headerBorderOpacity.getValue())>0)g.DrawRoundedRectangle(outer,headEdge);
   const float ax=b.x+b.w-12,ay=b.y+b.h/2;
   if(showArrow.getValue()&&b.w>=26&&b.h>=12){
    float dx=0,dy=1;switch(effectiveDirection()){case 1:dy=-1;break;case 2:dx=-1;dy=0;break;case 3:dx=1;dy=0;break;default:break;}
    if(showMenu.getValue()){dx=-dx;dy=-dy;}
    const float tx=ax+1.5f*dx,ty=ay+1.5f*dy,bx=ax-1.5f*dx,by=ay-1.5f*dy;
    g.DrawLine(bx-3*dy,by+3*dx,tx,ty,arrow,1.3f);g.DrawLine(tx,ty,bx+3*dy,by-3*dx,arrow,1.3f);
   }
   if(b.w>(showArrow.getValue()?34.f:14.f) )g.DrawTextU(selected>=0?label(entries[selected].name):std::string("Select"),tf,Rect(b.x+7,b.y,b.x+b.w-(showArrow.getValue()?24.f:7.f),b.y+b.h),editable()?headText:disabled,(int32_t)DrawTextOptions::Clip);
  }
  if(!showMenu.getValue()||l.panel.w<4||l.panel.h<4)return MP_OK;
  auto b=l.panel;auto outer=RoundedRect(Rect(b.x+0.5f,b.y+0.5f,b.x+b.w-0.5f,b.y+b.h-0.5f),rr(b));g.FillRoundedRectangle(outer,bg);g.DrawRoundedRectangle(outer,edge);
  if(l.rows<=0||l.cols<=0)return MP_OK;
  g.PushAxisAlignedClip(rect(l.body));
  // Visit only visible entries, not the entire grid of potentially empty cells.
  const int minor=l.horizontal?l.rows:l.cols;
  const int start=l.offset*minor; const int64_t end64=static_cast<int64_t>(l.offset+l.capacity)*minor;
  const int end=static_cast<int>((std::min)(end64,static_cast<int64_t>(entries.size())));
  for(int i=start;i<end;++i){const int major=i/minor-l.offset, rem=i%minor;int c=l.horizontal?major:rem,r=l.horizontal?rem:major;
   if(c<0||c>=l.cols||r<0||r>=l.rows)continue;
   const auto& e=entries[i];dropdown::Box cell{l.body.x+c*l.col+1,l.body.y+r*l.row+1,l.col-2,l.row-2};if(cell.w<4||cell.h<4)continue;const bool sel=i==selected, enabled=editable()&&e.selectable();
   if(e.type==enum_entry_type::Separator&&e.name.empty()){g.DrawLine(cell.x+3,cell.y+cell.h/2,cell.x+cell.w-3,cell.y+cell.h/2,line,1.f);continue;}
   if(sel)g.FillRoundedRectangle(RoundedRect(rect(cell),rr(cell,.5f)),active);else if(i==hovered&&enabled)g.FillRoundedRectangle(RoundedRect(rect(cell),rr(cell,.5f)),over);
   const bool mark=sel&&showCheck.getValue()&&cell.w>=34&&cell.h>=12;
   const float left=cell.x+5,right=cell.x+cell.w-(mark?19:5);if(right>left)g.DrawTextU(label(e.name),tf,Rect(left,cell.y,right,cell.y+cell.h),e.type!=enum_entry_type::Normal?group:!enabled?disabled:sel?activeText:normal,(int32_t)DrawTextOptions::Clip);
   if(mark){float x=cell.x+cell.w-12,y=cell.y+cell.h/2;g.DrawLine(x-4,y,x-1,y+3,tick,1.4f);g.DrawLine(x-1,y+3,x+4,y-3,tick,1.4f);}
  }
  g.PopAxisAlignedClip();
  if(l.limit>0&&l.track.w>0&&l.track.h>0){auto t=l.track;g.FillRoundedRectangle(RoundedRect(rect(t),3),track);if(l.horizontal){t.x+=l.thumbPos;t.w=l.thumb;}else{t.y+=l.thumbPos;t.h=l.thumb;}g.FillRoundedRectangle(RoundedRect(rect(t),3),thumb);}
  return MP_OK;
 }
 int32_t MP_STDCALL onPointerDown(int32_t flags,GmpiDrawing_API::MP1_POINT p) override {
  if(selecting||dragging)return MP_OK;if(hitTest(p)!=MP_OK)return MP_UNHANDLED;if(!(flags&GG_POINTER_FLAG_FIRSTBUTTON)||!editable())return MP_OK;auto l=geom();
  if(l.header.contains(p.x,p.y)){setOpen(!showMenu.getValue());return MP_OK;}
  if(l.track.contains(p.x,p.y)&&l.limit>0){float pos=l.horizontal?p.x-l.track.x:p.y-l.track.y;grab=pos>=l.thumbPos&&pos<=l.thumbPos+l.thumb?pos-l.thumbPos:l.thumb*.5f;if(getGuiHost()&&getGuiHost()->setCapture()==MP_OK){dragging=true;dragTo(l,p);}return MP_OK;}
  int i=l.hit(p.x,p.y);if(i<0||!entries[i].selectable())return MP_OK;
  const int id=entries[i].id;const bool close=closeOnSelect.getValue()&&!keepOpen.getValue();selecting=true;choice=id;selecting=false;if(close)setOpen(false);else repaint();return MP_OK;
 }
 int32_t MP_STDCALL onPointerMove(int32_t,GmpiDrawing_API::MP1_POINT p) override {auto l=geom();if(dragging){if(!getGuiHost()||!getCapture()){dragging=false;return MP_UNHANDLED;}dragTo(l,p);return MP_OK;}bool hh=l.header.contains(p.x,p.y);int i=showMenu.getValue()?l.hit(p.x,p.y):-1;if(i!=hovered||hh!=headerHovered){hovered=i;headerHovered=hh;repaint();}return hitTest(p);}
 int32_t MP_STDCALL onPointerUp(int32_t,GmpiDrawing_API::MP1_POINT p) override {if(dragging){stopDrag();return MP_OK;}return hitTest(p);}
 int32_t MP_STDCALL setHover(bool over) override {if(!over){clearHover();repaint();}return MP_OK;}
 int32_t MP_STDCALL onMouseWheel(int32_t,int32_t delta,GmpiDrawing_API::MP1_POINT p) override {if(!showMenu.getValue()||!geom().panel.contains(p.x,p.y))return MP_UNHANDLED;if(!dragging&&editable())setOffset(offset+(delta<0?1:delta>0?-1:0));return MP_OK;}
};
namespace { bool registered=Register<ModernDropdownGui>::withId(L"Pandocrator Modern Dropdown"); }

namespace { bool outsideLayerRegistered=Register<OutsideClickLayerGui>::withId(L"Pandocrator Dropdown Outside Click Layer"); }
