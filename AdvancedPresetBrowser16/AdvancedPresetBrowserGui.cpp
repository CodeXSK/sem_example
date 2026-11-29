#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "mp_sdk_gui2.h"
#include "Drawing.h"
#include "PresetRows.h"
#include "PresetLayout.h"
#include "PresetSidebar.h"

#include <algorithm>
#include <cstdint>
#include <cmath>
using namespace gmpi;
using namespace gmpi_gui;
using namespace GmpiDrawing;

class AdvancedPresetBrowserGui : public MpGuiGfxBase {
 IntGuiPin choice;
 StringGuiPin items;
 BoolGuiPin writable, greyed;
 FloatGuiPin rowHeight, fontSize, radius, columnWidth;
 StringGuiPin bgColor, borderColor, textColor, categoryColor, selectedColor, hoverColor, headerColor;
 FloatGuiPin opacity, backgroundOpacity; BoolGuiPin prefixCategories;
 BoolGuiPin showBrowser, closeOnSelect;
 BoolGuiPin keepOpen; FloatGuiPin sidebarWidth;
 std::wstring selectedKey=L"F"; std::vector<PresetRow> navigation; int navOffset=0;
 bool keepState=false, selecting=false, dragging=false, revealPending=false; float dragGrab=0;
 Color tint(const std::wstring& value,uint32_t fallback,float alpha=1.0f) { auto v=value; if(!v.empty()&&v[0]==L'#')v.erase(0,1); uint32_t rgb=fallback; if(v.size()==6&&v.find_first_not_of(L"0123456789abcdefABCDEF")==std::wstring::npos)rgb=static_cast<uint32_t>(std::stoul(v,nullptr,16)); return Color(rgb,bounded(opacity.getValue(),0.0f,1.0f,1.0f)*alpha); }
 static constexpr int keepHit=-2, navBase=-100;
 int offset=0, hover=-1;
 std::vector<PresetRow> rows;
 static float bounded(float v,float lo,float hi,float fallback) { return std::isfinite(v) ? std::clamp(v,lo,hi) : fallback; }
 float rh() { return bounded(rowHeight.getValue(),16.0f,80.0f,28.0f); }
 float side() { return (std::min)(bounded(sidebarWidth.getValue(),60.0f,600.0f,140.0f),(std::max)(1.0f,getRect().getWidth()*0.45f)); }
 float left() { return side()+12; }
 float bodyTop() { return 6; }
 float bodyBottom() { return (std::max)(bodyTop(),getRect().getHeight()-24.0f); }
 int visible() { return (int)bounded((bodyBottom()-bodyTop())/rh(),1.0f,100000.0f,1.0f); }
 int navVisible() { return (std::max)(0,visible()-(rootIndex(true)>=0?2:1)); }
 float cw() { return bounded(columnWidth.getValue(),80.0f,600.0f,180.0f); }
 int columnsVisible() { return (int)bounded((getRect().getWidth()-6-left())/cw(),1.0f,100000.0f,1.0f); }
 float actualWidth() { return bounded((getRect().getWidth()-6-left())/columnsVisible(),1.0f,10000000.0f,1.0f); }
 std::vector<PresetCell> cells;
 std::vector<int> subnav() { std::vector<int> v; for(int i=0;i<(int)navigation.size();++i) if(navigation[i].kind==3 && !navigation[i].key.empty() && !selectedKey.empty() && navigation[i].key.front()==selectedKey.front()) v.push_back(i); return v; }
 int userLine() { return visible()<2?-1:(std::min)(visible()-1,1+(int)subnav().size()); }
 int rootIndex(bool user) { for(int i=0;i<(int)navigation.size();++i) if(navigation[i].kind==(user?2:1)) return i; return -1; }
 int maxOffset() { return (std::max)(0,(cells.empty()?0:cells.back().column+1)-columnsVisible()); }
 float trackWidth() { return (std::max)(0.0f,getRect().getWidth()-6-left()); }
 float thumbWidth() { return maxOffset()>0?(std::min)(trackWidth(),(std::max)(12.0f,trackWidth()*columnsVisible()/(columnsVisible()+maxOffset()))):trackWidth(); }
 float thumbX() { return left()+(maxOffset()>0?(trackWidth()-thumbWidth())*offset/maxOffset():0); }
 void dragTo(float x) { float travel=trackWidth()-thumbWidth(); if(travel>0&&std::isfinite(x)) { const int next=(int)std::lround(std::clamp((x-left()-dragGrab)/travel,0.0f,1.0f)*maxOffset()); if(next!=offset){offset=next;hover=-1;if(getGuiHost())invalidateRect();} } }
 void keepChanged() { if(!selecting)keepState=keepOpen.getValue(); redraw(); }
 void visibilityChanged() { if(selecting&&keepState&&!showBrowser.getValue()) return; if(!showBrowser.getValue()&&dragging){dragging=false;if(getGuiHost()&&getCapture())releaseCapture();} if(showBrowser.getValue()&&!selecting) revealChoice(); else redraw(); }
 void clampScroll() { cells=presetLayout(rows,visible()); int total=cells.empty()?0:cells.back().column+1; offset=std::clamp(offset,0,(std::max)(0,total-columnsVisible())); navOffset=std::clamp(navOffset,0,(std::max)(0,(int)subnav().size()-navVisible())); }
 void redraw() { clampScroll(); hover=-1; if(getGuiHost())invalidateRect(); }
 void revealScroll() {
  if(!revealPending || trackWidth()<16 || bodyBottom()<=bodyTop()) return;
  for(const auto& cell:cells) if(rows[cell.index].id==choice.getValue()){
   offset=presetRevealOffset(cell.column,offset,columnsVisible(),cells.back().column+1); break;
  }
  auto v=subnav(); for(int i=0;i<(int)v.size();++i) if(navigation[v[i]].key==selectedKey){
   if(i<navOffset)navOffset=i; else if(navVisible()>0&&i>=navOffset+navVisible())navOffset=i-navVisible()+1; break;
  }
  revealPending=false;
 }
 void updateModel(bool follow) { const int id=choice.getValue(); auto model=presetSidebar(items.getValue(),selectedKey,prefixCategories.getValue(),follow?&id:nullptr); if(selectedKey!=model.selected){offset=0;navOffset=0;} selectedKey=std::move(model.selected); navigation=std::move(model.navigation); rows=std::move(model.content); revealPending=follow; redraw(); revealScroll(); if(getGuiHost())invalidateRect(); }
 void rebuild() { updateModel(!selecting); }
 void revealChoice() { if(selecting)redraw(); else updateModel(true); }
 int hit(GmpiDrawing_API::MP1_POINT p) {
  if(!std::isfinite(p.x)||!std::isfinite(p.y)||trackWidth()<16||bodyBottom()<=bodyTop()||p.x<6||p.x>=getRect().getWidth()-6||p.y<6||p.y>=getRect().getHeight()-6) return -1;
  if(p.y>=bodyBottom()) return p.x<left()?keepHit:-1;
  if(p.x<left()) { int y=(int)((p.y-bodyTop())/rh()); int index=-1; if(y==0) index=rootIndex(false); else if(y==userLine()&&rootIndex(true)>=0) index=rootIndex(true); else {auto v=subnav(); int n=y-1+navOffset; if(y<=navVisible()&&n>=0&&n<(int)v.size())index=v[n];} return index<0?-1:navBase-index; }
  int c=(int)((p.x-left())/actualWidth())+offset, y=(int)((p.y-bodyTop())/rh()); if(y>=visible()||y<0) return -1;
  for(const auto& cell:cells) if(cell.column==c&&cell.row==y) return cell.index; return -1;
 }

public:
 AdvancedPresetBrowserGui() {
  initializePin(0,choice,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::revealChoice));
  initializePin(1,items,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::rebuild));
  initializePin(2,writable); initializePin(3,greyed,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(4,rowHeight,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(5,fontSize,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(6,radius,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(7,columnWidth,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(8,bgColor,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(9,borderColor,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(10,textColor,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(11,categoryColor,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(12,selectedColor,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(13,hoverColor,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(14,headerColor,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(15,opacity,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(16,backgroundOpacity,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(17,prefixCategories,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::rebuild));
  initializePin(18,showBrowser,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::visibilityChanged));
  initializePin(19,closeOnSelect);
  initializePin(20,keepOpen,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::keepChanged));
  initializePin(21,sidebarWidth,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  rows.clear();
 }
 int32_t MP_STDCALL arrange(GmpiDrawing_API::MP1_RECT r) override { auto result=MpGuiGfxBase::arrange(r); clampScroll(); revealScroll(); hover=-1; if(getGuiHost())invalidateRect(); return result; }
 int32_t MP_STDCALL hitTest(GmpiDrawing_API::MP1_POINT p) override { return showBrowser.getValue() ? MpGuiGfxBase::hitTest(p) : MP_UNHANDLED; }
 int32_t MP_STDCALL OnRender(GmpiDrawing_API::IMpDeviceContext* dc) override {
  if(!showBrowser.getValue()||!dc) return MP_OK;
  Graphics g(dc); auto r=getRect(); float w=r.getWidth(),h=r.getHeight(); if(!std::isfinite(w)||!std::isfinite(h)||w<16||h<16) return MP_OK;
  auto bg=g.CreateSolidColorBrush(tint(bgColor.getValue(),0x17191eu,bounded(backgroundOpacity.getValue(),0.0f,1.0f,1.0f))); auto border=g.CreateSolidColorBrush(tint(borderColor.getValue(),0x383c46u));
  auto normal=g.CreateSolidColorBrush(tint(greyed.getValue()?L"777B83":textColor.getValue(),0xe1e5ebu)); auto muted=g.CreateSolidColorBrush(tint(categoryColor.getValue(),0x9ca9bbu));
  auto active=g.CreateSolidColorBrush(tint(selectedColor.getValue(),0x34445bu)); auto hoverBrush=g.CreateSolidColorBrush(tint(hoverColor.getValue(),0x292e38u)); auto header=g.CreateSolidColorBrush(tint(headerColor.getValue(),0x22262eu));
  float rad=bounded(radius.getValue(),0.0f,0.5f*(std::min)(w,h),4.0f);
  RoundedRect outer(0.5f,0.5f,w-0.5f,h-0.5f,rad); g.FillRoundedRectangle(outer,bg); g.DrawRoundedRectangle(outer,border);
  auto tf=g.GetFactory().CreateTextFormat(bounded(fontSize.getValue(),8.0f,36.0f,13.0f),"Arial"); tf.SetParagraphAlignment(ParagraphAlignment::Center);
  g.PushAxisAlignedClip(Rect(6,6,w-6,h-6));
  auto footerFormat=g.GetFactory().CreateTextFormat(bounded(fontSize.getValue()*0.8f,8.0f,28.0f,11.0f),"Arial"); footerFormat.SetParagraphAlignment(ParagraphAlignment::Center);
  auto cyan=g.CreateSolidColorBrush(tint(L"24D7F2",0x24d7f2u));
  g.DrawTextU("Keep Open",footerFormat,Rect(12,bodyBottom(),left()-3,h-6),keepState?cyan:muted,(int32_t)DrawTextOptions::Clip);
  if(maxOffset()>0&&trackWidth()>0){g.FillRectangle(Rect(left(),h-13,w-6,h-7),header);g.FillRectangle(Rect(thumbX(),h-13,thumbX()+thumbWidth(),h-7),cyan);}
  g.PopAxisAlignedClip();
  if(bodyBottom()<=bodyTop()||w<=left()+16) return MP_OK;
  g.PushAxisAlignedClip(Rect(6,bodyTop(),left()-3,bodyBottom()));
  auto drawNav=[&](int i,int line){if(i<0||i>=(int)navigation.size()||line<0||line>=visible())return; const auto& n=navigation[i]; float y=bodyTop()+line*rh(); Rect r(6,y,left()-5,y+rh()-2); RoundedRect rr(r,4); g.FillRoundedRectangle(rr,n.key==selectedKey?active:(hover==navBase-i?hoverBrush:header)); float indent=n.kind==3?8.0f+(std::min)(n.depth,4)*8.0f:8.0f; g.DrawTextU(presetUtf8(n.name),tf,Rect(6+indent,y,left()-7,y+rh()-2),n.key==selectedKey?normal:muted,(int32_t)DrawTextOptions::Clip);};
  drawNav(rootIndex(false),0); auto v=subnav(); for(int j=0;j<navVisible()&&j+navOffset<(int)v.size()&&j+1<visible()-(rootIndex(true)>=0?1:0);++j)drawNav(v[j+navOffset],j+1); if(visible()>1)drawNav(rootIndex(true),userLine());
  g.PopAxisAlignedClip();
  g.PushAxisAlignedClip(Rect(left(),bodyTop(),w-6,bodyBottom()));
  for(const auto& cell:cells) {
   int col=cell.column-offset; if(col<0||col>=columnsVisible()) continue;
   int i=cell.index; if(i<0||i>=(int)rows.size())continue; auto& row=rows[i]; float y=bodyTop()+cell.row*rh(), x=left()+col*actualWidth();
   Rect rr(x+2,y,x+actualWidth()-2,y+rh()-2); RoundedRect round(rr,4);
   bool selected=row.kind==0 && row.id==choice.getValue();
   if(selected) g.FillRoundedRectangle(round,active); else if(i==hover) g.FillRoundedRectangle(round,hoverBrush); else if(row.kind) g.FillRoundedRectangle(round,header);
   std::wstring label=row.name;
   if(row.kind) label=(row.open?L"v  ":L">  ")+label;
   g.DrawTextU(presetUtf8(label),tf,Rect(x+8.0f,y,x+actualWidth()-8,y+rh()-2),row.kind?muted:normal,(int32_t)DrawTextOptions::Clip);
  }
  g.PopAxisAlignedClip(); return MP_OK;
 }
 int32_t MP_STDCALL onPointerMove(int32_t, GmpiDrawing_API::MP1_POINT p) override { if(dragging){if(!getGuiHost()||!getCapture()){dragging=false;return MP_UNHANDLED;}dragTo(p.x);return MP_OK;} if(!showBrowser.getValue()) return MP_UNHANDLED; int i=hit(p); if(i!=hover){hover=i;invalidateRect();} return MP_OK; }
 int32_t MP_STDCALL onPointerDown(int32_t flags,GmpiDrawing_API::MP1_POINT p) override { if(selecting)return MP_OK; if(!showBrowser.getValue()) return MP_UNHANDLED; if(!(flags&GG_POINTER_FLAG_FIRSTBUTTON)||!writable.getValue()||greyed.getValue()) return MP_OK; if(std::isfinite(p.x)&&std::isfinite(p.y)&&p.y>=getRect().getHeight()-24&&p.y<getRect().getHeight()&&p.x>=left()&&p.x<=getRect().getWidth()-6&&maxOffset()>0){float tx=thumbX(); dragGrab=p.x>=tx&&p.x<=tx+thumbWidth()?p.x-tx:thumbWidth()*0.5f; if(getGuiHost()&&getGuiHost()->setCapture()==MP_OK){dragging=true;dragTo(p.x);}return MP_OK;} int i=hit(p); if(i==keepHit){ keepState=!keepState; keepOpen=keepState; redraw(); return MP_OK; } if(i<=navBase){int n=navBase-i; if(n>=0&&n<(int)navigation.size()&&selectedKey!=navigation[n].key){selectedKey=navigation[n].key;offset=0;navOffset=0;updateModel(false);} return MP_OK;} if(i<0||i>=(int)rows.size()||rows[i].kind!=0) return MP_OK; const int id=rows[i].id; const bool pinned=keepState; const bool close=closeOnSelect.getValue()&&!pinned; selecting=true; choice=id; if(pinned){keepState=true; if(!keepOpen.getValue())keepOpen=true; if(!showBrowser.getValue())showBrowser=true; redraw();} else if(close)showBrowser=false; selecting=false; return MP_OK; }
 int32_t MP_STDCALL setHover(bool over) override { if(!over&&hover!=-1){hover=-1;if(getGuiHost())invalidateRect();} return MP_OK; }
 int32_t MP_STDCALL onPointerUp(int32_t,GmpiDrawing_API::MP1_POINT) override { if(dragging){dragging=false;if(getGuiHost()&&getCapture())releaseCapture();return MP_OK;} return showBrowser.getValue()?MP_OK:MP_UNHANDLED; }
 int32_t MP_STDCALL onMouseWheel(int32_t,int32_t delta,GmpiDrawing_API::MP1_POINT p) override { if(!showBrowser.getValue()) return MP_UNHANDLED; if(dragging||!std::isfinite(p.x))return MP_OK; int step=delta>0?-1:delta<0?1:0; if(p.x<left())navOffset+=step;else offset+=step; redraw(); return MP_OK; }

};
namespace { bool registered=Register<AdvancedPresetBrowserGui>::withId(L"Pandocrator Advanced Preset Browser"); }
