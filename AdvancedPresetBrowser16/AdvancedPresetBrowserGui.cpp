#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "mp_sdk_gui2.h"
#include "Drawing.h"
#include "PresetRows.h"
#include "PresetLayout.h"
#include "PresetSidebar.h"
#include "PresetDisplay.h"
#include "PresetFolderIcon.h"
#include "PresetViewState.h"
#include "PresetListFacts.h"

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
 StringGuiPin factoryBg, subBg, userBg, factoryActive, subActive, userActive, factoryHover, subHover, userHover, factoryText, subText, userText, navActiveText, keepActive, keepInactive, scrollThumb, scrollTrack;
 BoolGuiPin hideEmoji; StringGuiPin greyedText;
 std::wstring selectedKey=presetFactoryAllKey(), drawer; std::vector<PresetRow> navigation; std::vector<int> drawerLines; int navOffset=0;
 PresetViewState viewState; PresetListFacts listFacts; bool factoryExpanded=true;
 bool keepState=false, selecting=false, dragging=false, navDragging=false, revealPending=false; float dragGrab=0;
 Color tint(const std::wstring& value,uint32_t fallback,float alpha=1.0f) { auto v=value; if(!v.empty()&&v[0]==L'#')v.erase(0,1); uint32_t rgb=fallback; if(v.size()==6&&v.find_first_not_of(L"0123456789abcdefABCDEF")==std::wstring::npos)rgb=static_cast<uint32_t>(std::stoul(v,nullptr,16)); return Color(rgb,bounded(opacity.getValue(),0.0f,1.0f,1.0f)*alpha); }
 // Empty override inherits the existing theme pin (including user-supplied colors).
 std::wstring inheritColor(const StringGuiPin& overridePin,const StringGuiPin& basePin) { auto v=overridePin.getValue();return v.empty()?basePin.getValue():v; }
 std::string display(const std::wstring& label) { return presetUtf8(hideEmoji.getValue()?presetDisplayLabel(label):label); }
 static constexpr int keepHit=-2, initHit=-3, navBase=-100;
 int offset=0, hover=-1;
 std::vector<PresetRow> rows;
 static float bounded(float v,float lo,float hi,float fallback) { return std::isfinite(v) ? std::clamp(v,lo,hi) : fallback; }
 float rh() { return bounded(rowHeight.getValue(),16.0f,80.0f,28.0f); }
 float side() { return (std::min)(bounded(sidebarWidth.getValue(),60.0f,600.0f,140.0f),(std::max)(1.0f,getRect().getWidth()*0.45f)); }
 float left() { return side()+12; }
 float bodyTop() { return 6; }
 float bodyBottom() { return (std::max)(bodyTop(),getRect().getHeight()-24.0f); }
 int visible() { return (int)bounded((bodyBottom()-bodyTop())/rh(),1.0f,100000.0f,1.0f); }
 // Reserve a pinned row only when at least one category row also fits.
 float navTop() { return bodyBottom()-bodyTop()>=2.0f*rh()?bodyTop()+rh():bodyTop(); }
 int navVisible() { return (int)bounded((bodyBottom()-navTop())/rh(),0.0f,100000.0f,0.0f); }
 float cw() { return bounded(columnWidth.getValue(),80.0f,600.0f,180.0f); }
 int columnsVisible() { return (int)bounded((getRect().getWidth()-6-left())/cw(),1.0f,100000.0f,1.0f); }
 float actualWidth() { return bounded((getRect().getWidth()-6-left())/columnsVisible(),1.0f,10000000.0f,1.0f); }
 std::vector<PresetCell> cells;
 int navLimit() { return presetNavLimit((int)drawerLines.size(),navVisible()); }
 float navTrackHeight() { return (std::max)(0.0f,bodyBottom()-navTop()); }
 float navTrackX() { return left()-12.0f; }
 bool navBar() { return navLimit()>0&&navVisible()>0&&navTrackHeight()>12.0f; }
 float navRight() { return navBar()?navTrackX()-3.0f:left()-5.0f; }
 PresetScrollGeometry navGeometry() { return presetScrollGeometry(navTrackHeight(),(int)drawerLines.size(),navVisible(),navOffset); }
 void dragNavTo(float y) { const auto geo=navGeometry();const int next=presetDragOffset(y-navTop(),dragGrab,navTrackHeight(),geo.thumb,navLimit(),navOffset);if(next!=navOffset){revealPending=false;navOffset=next;hover=-1;if(getGuiHost())invalidateRect();} }
 void stopDrag() { const bool captured=dragging||navDragging;dragging=navDragging=false;if(captured&&getGuiHost()&&getCapture())releaseCapture(); }
 void refreshDrawer() { drawerLines=presetDrawerLines(navigation,drawer,factoryExpanded);navOffset=std::clamp(navOffset,0,navLimit()); }
 int maxOffset() { return (std::max)(0,(cells.empty()?0:cells.back().column+1)-columnsVisible()); }
 float trackWidth() { return (std::max)(0.0f,getRect().getWidth()-6-left()); }
 float thumbWidth() { return maxOffset()>0?(std::min)(trackWidth(),(std::max)(12.0f,trackWidth()*columnsVisible()/(columnsVisible()+maxOffset()))):trackWidth(); }
 float thumbX() { return left()+(maxOffset()>0?(trackWidth()-thumbWidth())*offset/maxOffset():0); }
 void dragTo(float x) { float travel=trackWidth()-thumbWidth(); if(travel>0&&std::isfinite(x)) { const int next=(int)std::lround(std::clamp((x-left()-dragGrab)/travel,0.0f,1.0f)*maxOffset()); if(next!=offset){revealPending=false;offset=next;hover=-1;if(getGuiHost())invalidateRect();} } }
 void keepChanged() { if(!selecting)keepState=keepOpen.getValue(); redraw(); }
 void visibilityChanged() { if(selecting&&keepState&&!showBrowser.getValue()) return; if(!showBrowser.getValue())stopDrag(); redraw(); if(showBrowser.getValue())revealScroll(); }
 void clampScroll() { cells=presetLayout(rows,visible()); int total=cells.empty()?0:cells.back().column+1; offset=std::clamp(offset,0,(std::max)(0,total-columnsVisible())); navOffset=std::clamp(navOffset,0,navLimit()); }
 void redraw() { clampScroll(); hover=-1; if(getGuiHost())invalidateRect(); }
 void revealScroll() {
  if(!revealPending || trackWidth()<16 || bodyBottom()<=bodyTop()) return;
  for(const auto& cell:cells) if(rows[cell.index].id==choice.getValue()){
   offset=presetRevealOffset(cell.column,offset,columnsVisible(),cells.back().column+1); break;
  }
  auto revealKey=selectedKey;
  const int selectedNav=presetFindNav(navigation,selectedKey);
  const int root=presetRootIndex(navigation,selectedNav);
  if(root>=0&&!presetDrawerExpanded(navigation[root],drawer,factoryExpanded))revealKey=navigation[root].key;
  for(int i=0;navVisible()>0&&i<(int)drawerLines.size();++i) if(navigation[drawerLines[i]].key==revealKey){navOffset=presetNavReveal(i,navOffset,(int)drawerLines.size(),navVisible());break;}
  revealPending=false;
 }
 void updateModel(bool follow) {
  const int id=choice.getValue();
  auto model=presetBrowserView(items.getValue(),selectedKey,prefixCategories.getValue(),follow&&listFacts.choiceIdentity?&id:nullptr,drawer,factoryExpanded,viewState.initialReveal());
  if(selectedKey!=model.selected){offset=0;revealPending=false;}
  selectedKey=std::move(model.selected);navigation=std::move(model.navigation);rows=std::move(model.content);
  drawer=presetResolveDrawer(navigation,drawer);
  refreshDrawer();
  if(!listFacts.choiceIdentity)revealPending=false;
  if(follow&&listFacts.choiceIdentity&&std::any_of(rows.begin(),rows.end(),[id](const PresetRow& p){return p.id==id;})){viewState.resolved();revealPending=true;}
  redraw();revealScroll();if(getGuiHost())invalidateRect();
 }
 void chooseNav(int n,float x) {
  if(n<0||n>=(int)navigation.size())return;
  const auto key=navigation[n].key;
  const bool root=presetRoot(navigation[n]);
  const bool arrow=root&&presetHasChildren(navigation,n)&&presetDrawerArrowHit(x,6.0f,navRight());
  if(arrow){
   // Only the right-hand zone changes drawer state; leave list and scroll alone.
   if(navigation[n].kind==1)factoryExpanded=!factoryExpanded;
   else drawer=presetToggleDrawer(navigation,drawer,n);
   refreshDrawer();redraw();
  }else{
   viewState.manualNavigation();revealPending=false;
   const auto target=root?presetAllKey(key):key;
   if(selectedKey!=target){selectedKey=target;offset=0;updateModel(false);}else redraw();
  }
  // Keep the clicked row visible after expanding/collapsing.
  for(int j=0;j<(int)drawerLines.size();++j)if(navigation[drawerLines[j]].key==key){navOffset=presetNavReveal(j,navOffset,(int)drawerLines.size(),navVisible());break;}
  if(getGuiHost())invalidateRect();
 }
 void observeHostChoice() {
  const int id=choice.getValue();viewState.observeChoice(id);
  listFacts=presetListFacts(items.getValue(),id);viewState.observeIdentity(listFacts.choiceIdentity);
 }
 void rebuild() { stopDrag();observeHostChoice();updateModel(!selecting&&viewState.needsReveal()); }
 void revealChoice() { observeHostChoice(); if(selecting)redraw(); else if(viewState.needsReveal())updateModel(true); else redraw(); }
 void selectPreset(int id) {
  const bool pinned=keepState;const bool close=closeOnSelect.getValue()&&!pinned;
  viewState.localChoice(id);viewState.observeIdentity(presetListFacts(items.getValue(),id).choiceIdentity);
  revealPending=false;selecting=true;choice=id;
  observeHostChoice();
  if(pinned){keepState=true;if(!keepOpen.getValue())keepOpen=true;if(!showBrowser.getValue())showBrowser=true;}
  else if(close)showBrowser=false;
  selecting=false;
  if(viewState.needsReveal())updateModel(true);else redraw();
 }
 void selectInit() {
  if(!listFacts.initId)return;
  const int id=*listFacts.initId;viewState.manualNavigation();selectedKey=presetFactoryAllKey();offset=0;
  updateModel(false);
  selectPreset(id);
  // The Init shortcut is intentionally separate from drawer expansion.
  revealPending=true;revealScroll();if(getGuiHost())invalidateRect();
 }
 int hit(GmpiDrawing_API::MP1_POINT p) {
  if(!std::isfinite(p.x)||!std::isfinite(p.y)||trackWidth()<16||bodyBottom()<=bodyTop()||p.x<6||p.x>=getRect().getWidth()-6||p.y<6||p.y>=getRect().getHeight()-6) return -1;
  if(p.y>=bodyBottom()) return p.x<left()?keepHit:-1;
  if(p.x<left()) { if(p.y<navTop())return p.x<navRight()?initHit:-1; int y=(int)((p.y-navTop())/rh()); if(p.x>=navRight())return -1; int index=y+navOffset;return y>=0&&y<navVisible()&&index>=0&&index<(int)drawerLines.size()?navBase-drawerLines[index]:-1; }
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
  initializePin(22,factoryBg,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(23,subBg,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(24,userBg,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(25,factoryActive,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(26,subActive,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(27,userActive,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(28,factoryHover,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(29,subHover,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(30,userHover,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(31,factoryText,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(32,subText,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(33,userText,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(34,navActiveText,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(35,keepActive,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(36,keepInactive,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(37,scrollThumb,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(38,scrollTrack,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(39,hideEmoji,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(40,greyedText,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  rows.clear();
 }
 int32_t MP_STDCALL arrange(GmpiDrawing_API::MP1_RECT r) override { stopDrag(); auto result=MpGuiGfxBase::arrange(r); clampScroll(); revealScroll(); hover=-1; if(getGuiHost())invalidateRect(); return result; }
 int32_t MP_STDCALL hitTest(GmpiDrawing_API::MP1_POINT p) override { return showBrowser.getValue() ? MpGuiGfxBase::hitTest(p) : MP_UNHANDLED; }
 int32_t MP_STDCALL OnRender(GmpiDrawing_API::IMpDeviceContext* dc) override {
  if(!showBrowser.getValue()||!dc) return MP_OK;
  Graphics g(dc); auto r=getRect(); float w=r.getWidth(),h=r.getHeight(); if(!std::isfinite(w)||!std::isfinite(h)||w<16||h<16) return MP_OK;
  auto bg=g.CreateSolidColorBrush(tint(bgColor.getValue(),0x17191eu,bounded(backgroundOpacity.getValue(),0.0f,1.0f,1.0f))); auto border=g.CreateSolidColorBrush(tint(borderColor.getValue(),0x383c46u));
  auto normal=g.CreateSolidColorBrush(tint(greyed.getValue()?greyedText.getValue():textColor.getValue(),greyed.getValue()?0x777b83u:0xe1e5ebu)); auto muted=g.CreateSolidColorBrush(tint(categoryColor.getValue(),0x9ca9bbu));
  auto active=g.CreateSolidColorBrush(tint(selectedColor.getValue(),0x34445bu)); auto hoverBrush=g.CreateSolidColorBrush(tint(hoverColor.getValue(),0x292e38u)); auto header=g.CreateSolidColorBrush(tint(headerColor.getValue(),0x22262eu));
  float rad=bounded(radius.getValue(),0.0f,0.5f*(std::min)(w,h),4.0f);
  RoundedRect outer(0.5f,0.5f,w-0.5f,h-0.5f,rad); g.FillRoundedRectangle(outer,bg); g.DrawRoundedRectangle(outer,border);
  auto tf=g.GetFactory().CreateTextFormat(bounded(fontSize.getValue(),8.0f,36.0f,13.0f),"Arial"); tf.SetParagraphAlignment(ParagraphAlignment::Center);
  g.PushAxisAlignedClip(Rect(6,6,w-6,h-6));
  auto footerFormat=g.GetFactory().CreateTextFormat(bounded(fontSize.getValue()*0.8f,8.0f,28.0f,11.0f),"Arial"); footerFormat.SetParagraphAlignment(ParagraphAlignment::Center);
  auto keepOn=g.CreateSolidColorBrush(tint(keepActive.getValue(),0x24d7f2u));
  auto keepOff=g.CreateSolidColorBrush(tint(inheritColor(keepInactive,categoryColor),0x9ca9bbu));
  auto thumb=g.CreateSolidColorBrush(tint(scrollThumb.getValue(),0x24d7f2u));
  auto track=g.CreateSolidColorBrush(tint(inheritColor(scrollTrack,headerColor),0x22262eu));
  g.DrawTextU("Keep Open",footerFormat,Rect(12,bodyBottom(),left()-3,h-6),keepState?keepOn:keepOff,(int32_t)DrawTextOptions::Clip);
  if(maxOffset()>0&&trackWidth()>0){g.FillRectangle(Rect(left(),h-13,w-6,h-7),track);g.FillRectangle(Rect(thumbX(),h-13,thumbX()+thumbWidth(),h-7),thumb);}
  g.PopAxisAlignedClip();
  if(bodyBottom()<=bodyTop()||w<=left()+16) return MP_OK;
  g.PushAxisAlignedClip(Rect(6,bodyTop(),left()-3,bodyBottom()));
  // Pinned Init shortcut, independent of the scrolling category list.
  if(navTop()>bodyTop()){
   const bool enabled=listFacts.initId.has_value()&&!greyed.getValue()&&writable.getValue();
   const bool current=enabled&&listFacts.choiceIdentity&&*listFacts.initId==choice.getValue();
   auto initBrush=g.CreateSolidColorBrush(current?tint(inheritColor(factoryActive,selectedColor),0x34445bu):enabled&&hover==initHit?tint(inheritColor(factoryHover,hoverColor),0x292e38u):tint(inheritColor(factoryBg,headerColor),0x22262eu));
   auto initText=g.CreateSolidColorBrush(!enabled?tint(greyedText.getValue(),0x777b83u):current?tint(inheritColor(navActiveText,textColor),0xe1e5ebu):tint(inheritColor(factoryText,categoryColor),0x9ca9bbu));
   const float bottom=navTop()-2.0f;
   if(bottom>bodyTop()&&navRight()>6.0f){g.FillRoundedRectangle(RoundedRect(Rect(6,bodyTop(),navRight(),bottom),4),initBrush);
    if(navRight()>16.0f)g.DrawTextU("Init",tf,Rect(14,bodyTop(),navRight()-2,bottom),initText,(int32_t)DrawTextOptions::Clip);}
  }
  auto drawNav=[&](int i,int line){
   if(i<0||i>=(int)navigation.size()||line<0||line>=navVisible())return;
   const auto& n=navigation[i]; float y=navTop()+line*rh(); Rect r(6,y,navRight(),y+rh()-2); RoundedRect rr(r,4);
   const bool collapsedRoot=presetRoot(n)&&!presetDrawerExpanded(n,drawer,factoryExpanded);
   const auto contentKey=presetContentKey(selectedKey);
   const bool chosen=n.key==selectedKey||(collapsedRoot&&contentKey.compare(0,n.key.size(),n.key)==0), over=hover==navBase-i;
   const auto& bgPin=n.kind==1?factoryBg:(n.kind==2||n.kind==4)?userBg:subBg;
   const auto& activePin=n.kind==1?factoryActive:(n.kind==2||n.kind==4)?userActive:subActive;
   const auto& hoverPin=n.kind==1?factoryHover:(n.kind==2||n.kind==4)?userHover:subHover;
   const auto& txtPin=n.kind==1?factoryText:(n.kind==2||n.kind==4)?userText:subText;
   auto navBrush=g.CreateSolidColorBrush(chosen?tint(inheritColor(activePin,selectedColor),0x34445bu):over?tint(inheritColor(hoverPin,hoverColor),0x292e38u):tint(inheritColor(bgPin,headerColor),0x22262eu));
   auto navText=g.CreateSolidColorBrush(greyed.getValue()?tint(greyedText.getValue(),0x777b83u):chosen?tint(inheritColor(navActiveText,textColor),0xe1e5ebu):tint(inheritColor(txtPin,categoryColor),0x9ca9bbu));
   g.FillRoundedRectangle(rr,navBrush);
   const float iconSize=presetFolderSize(bounded(fontSize.getValue(),8.0f,36.0f,13.0f),rh(),r.getWidth());
   const float iconSpace=iconSize>0.0f?iconSize+6.0f:0.0f;
   const bool hasChildren=presetRoot(n)&&presetHasChildren(navigation,i);
   const float split=presetDrawerSplit(6.0f,navRight());
   const float textRight=hasChildren?split-2.0f:navRight()-2.0f;
   float indent=8.0f;
   if(presetHasFolderIcon(n.kind)&&iconSize>0.0f){
    const float ix=14.0f, iy=y+(rh()-2.0f-iconSize)*0.5f;
    const float stroke=std::clamp(iconSize*0.09f,1.0f,1.6f);
    for(size_t j=1;j<presetFolderOutline.size();++j){
     const auto a=presetFolderOutline[j-1], b=presetFolderOutline[j];
     g.DrawLine(ix+a.x*iconSize,iy+a.y*iconSize,ix+b.x*iconSize,iy+b.y*iconSize,navText,stroke);
    }
    indent+=iconSpace;
   } else if(n.kind==3){
    // Align descendants beneath the root label; keep narrow sidebars usable.
    indent+=iconSpace+(std::min)(n.depth,4)*8.0f;
   }
   const float textLeft=(std::min)(6.0f+indent,(std::max)(14.0f,textRight-12.0f));
   if(textLeft<textRight)g.DrawTextU(display(n.name),tf,Rect(textLeft,y,textRight,y+rh()-2),navText,(int32_t)DrawTextOptions::Clip);
   if(hasChildren&&r.getWidth()>28.0f){const float cx=(split+navRight())*0.5f,cy=y+(rh()-2.0f)*0.5f;
    if(presetDrawerExpanded(n,drawer,factoryExpanded)){g.DrawLine(cx-3,cy-2,cx,cy+1,navText,1.2f);g.DrawLine(cx,cy+1,cx+3,cy-2,navText,1.2f);}
    else{g.DrawLine(cx-1,cy-3,cx+2,cy,navText,1.2f);g.DrawLine(cx+2,cy,cx-1,cy+3,navText,1.2f);}}

  };
  for(int j=0;j<navVisible()&&j+navOffset<(int)drawerLines.size();++j)drawNav(drawerLines[j+navOffset],j);
  if(navBar()){const auto geo=navGeometry();float x=navTrackX(),y=navTop()+geo.position;g.FillRoundedRectangle(RoundedRect(Rect(x,navTop(),x+6,bodyBottom()),3),track);g.FillRoundedRectangle(RoundedRect(Rect(x,y,x+6,y+geo.thumb),3),thumb);}
  g.PopAxisAlignedClip();
  g.PushAxisAlignedClip(Rect(left(),bodyTop(),w-6,bodyBottom()));
  for(const auto& cell:cells) {
   int col=cell.column-offset; if(col<0||col>=columnsVisible()) continue;
   int i=cell.index; if(i<0||i>=(int)rows.size())continue; auto& row=rows[i]; float y=bodyTop()+cell.row*rh(), x=left()+col*actualWidth();
   Rect rr(x+2,y,x+actualWidth()-2,y+rh()-2); RoundedRect round(rr,4);
   bool selected=row.kind==0 && listFacts.choiceIdentity && row.id==choice.getValue();
   if(selected) g.FillRoundedRectangle(round,active); else if(i==hover) g.FillRoundedRectangle(round,hoverBrush); else if(row.kind) g.FillRoundedRectangle(round,header);
   std::wstring label=row.name;
   if(row.kind) label=(row.open?L"v  ":L">  ")+label;
   g.DrawTextU(display(label),tf,Rect(x+8.0f,y,x+actualWidth()-8,y+rh()-2),row.kind?muted:normal,(int32_t)DrawTextOptions::Clip);
  }
  g.PopAxisAlignedClip(); return MP_OK;
 }
 int32_t MP_STDCALL onPointerMove(int32_t, GmpiDrawing_API::MP1_POINT p) override { if(dragging||navDragging){if(!getGuiHost()||!getCapture()){dragging=navDragging=false;return MP_UNHANDLED;}if(navDragging)dragNavTo(p.y);else dragTo(p.x);return MP_OK;} if(!showBrowser.getValue()) return MP_UNHANDLED; int i=hit(p); if(i!=hover){hover=i;invalidateRect();} return MP_OK; }
 int32_t MP_STDCALL onPointerDown(int32_t flags,GmpiDrawing_API::MP1_POINT p) override { if(selecting||dragging||navDragging)return MP_OK; if(!showBrowser.getValue()) return MP_UNHANDLED; if(!(flags&GG_POINTER_FLAG_FIRSTBUTTON)||!writable.getValue()||greyed.getValue()) return MP_OK; if(navBar()&&std::isfinite(p.x)&&std::isfinite(p.y)&&p.x>=navTrackX()-2&&p.x<=left()-3&&p.y>=navTop()&&p.y<bodyBottom()){const auto geo=navGeometry();const float y=navTop()+geo.position;dragGrab=p.y>=y&&p.y<=y+geo.thumb?p.y-y:geo.thumb*0.5f;if(getGuiHost()&&getGuiHost()->setCapture()==MP_OK){navDragging=true;dragNavTo(p.y);}return MP_OK;} if(std::isfinite(p.x)&&std::isfinite(p.y)&&p.y>=getRect().getHeight()-24&&p.y<getRect().getHeight()&&p.x>=left()&&p.x<=getRect().getWidth()-6&&maxOffset()>0){float tx=thumbX(); dragGrab=p.x>=tx&&p.x<=tx+thumbWidth()?p.x-tx:thumbWidth()*0.5f; if(getGuiHost()&&getGuiHost()->setCapture()==MP_OK){dragging=true;dragTo(p.x);}return MP_OK;} int i=hit(p); if(i==keepHit){ keepState=!keepState; keepOpen=keepState; redraw(); return MP_OK; } if(i==initHit){selectInit();return MP_OK;} if(i<=navBase){int n=navBase-i; chooseNav(n,p.x); return MP_OK;} if(i<0||i>=(int)rows.size()||rows[i].kind!=0) return MP_OK; const int id=rows[i].id;selectPreset(id);return MP_OK; }
 int32_t MP_STDCALL setHover(bool over) override { if(!over&&hover!=-1){hover=-1;if(getGuiHost())invalidateRect();} return MP_OK; }
 int32_t MP_STDCALL onPointerUp(int32_t,GmpiDrawing_API::MP1_POINT) override { if(dragging||navDragging){stopDrag();return MP_OK;} return showBrowser.getValue()?MP_OK:MP_UNHANDLED; }
 int32_t MP_STDCALL onMouseWheel(int32_t,int32_t delta,GmpiDrawing_API::MP1_POINT p) override { if(!showBrowser.getValue()) return MP_UNHANDLED; if(dragging||navDragging||!std::isfinite(p.x))return MP_OK; revealPending=false;int step=delta>0?-1:delta<0?1:0; if(p.x<left())navOffset=std::clamp(navOffset+step,0,navLimit());else offset=std::clamp(offset+step,0,maxOffset());hover=-1;if(getGuiHost())invalidateRect(); return MP_OK; }

};
namespace { bool registered=Register<AdvancedPresetBrowserGui>::withId(L"Pandocrator Advanced Preset Browser"); }

// Separate GUI-only state bridge. No host parameter, DSP or preset state.
class PresetBrowserToggleGui : public MpGuiInvisibleBase {
 FloatGuiPin animation; BoolGuiPin value; bool syncing=false, ready=false;
 void fromAnimation(){if(!ready||syncing)return;syncing=true;const bool on=std::isfinite(animation.getValue())&&animation.getValue()>=0.5f;value=on;animation=value.getValue()?1.f:0.f;syncing=false;}
 void fromValue(){if(!ready||syncing)return;syncing=true;animation=value.getValue()?1.f:0.f;syncing=false;}
public:
 PresetBrowserToggleGui(){initializePin(0,animation,static_cast<MpGuiBaseMemberPtr2>(&PresetBrowserToggleGui::fromAnimation));initializePin(1,value,static_cast<MpGuiBaseMemberPtr2>(&PresetBrowserToggleGui::fromValue));}
 int32_t MP_STDCALL initialize() override {
  const auto result=MpGuiInvisibleBase::initialize();
  if(result!=MP_OK)return result;
  // The host connects GUI pins before initialize(). Never treat initial
  // values as a user click. Publish OFF even if the cached value is zero.
  syncing=true;
  if(value.getValue())value=false;else value.sendPinUpdate();
  if(animation.getValue()!=0.f)animation=0.f;else animation.sendPinUpdate();
  syncing=false;ready=true;
  return result;
 }
};
namespace { bool toggleRegistered=Register<PresetBrowserToggleGui>::withId(L"Pandocrator Preset Browser Toggle"); }
