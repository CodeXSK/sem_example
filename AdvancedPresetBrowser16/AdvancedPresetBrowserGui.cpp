#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "mp_sdk_gui2.h"
#include "Drawing.h"
#include "SafeMenuGraphics.h"
#include "PresetRows.h"
#include "PresetLayout.h"
#include "PresetSidebar.h"
#include "PresetDisplay.h"
#include "PresetFolderIcon.h"
#include "PresetViewState.h"
#include "PresetListFacts.h"
#include "PresetDirection.h"
#include "CheckedGuiPins.h"

#include <algorithm>
#include <cstdint>
#include <cmath>
using namespace gmpi;
using namespace gmpi_gui;
using namespace GmpiDrawing;
#include "OutsideClickLayer.h"

class AdvancedPresetBrowserGui : public CheckedGuiPins<MpGuiGfxBase> {
 IntGuiPin choice;
 BoolGuiPin menuOpen, dismissRequest, showArrow;
 bool outsideReady=false, lastDismiss=false;
 void publishOpen(){if(outsideReady&&getHost())menuOpen=showBrowser.getValue();}
 void outsideDismiss(){
  const bool v=dismissRequest.getValue();
  const bool changed=v!=lastDismiss;lastDismiss=v;
  if(!outsideReady||!changed||!showBrowser.getValue()||selecting)return;
  showBrowser=false;visibilityChanged();
 }
 StringGuiPin items;
 BoolGuiPin writable, greyed;
 FloatGuiPin rowHeight, fontSize, radius, columnWidth;
 StringGuiPin bgColor, borderColor, textColor, categoryColor, selectedColor, hoverColor, headerColor;
 FloatGuiPin opacity, backgroundOpacity; BoolGuiPin prefixCategories;
 BoolGuiPin showBrowser, closeOnSelect;
 BoolGuiPin keepOpen; FloatGuiPin sidebarWidth;
 StringGuiPin factoryBg, subBg, userBg, factoryActive, subActive, userActive, factoryHover, subHover, userHover, factoryText, subText, userText, navActiveText, keepActive, keepInactive, scrollThumb, scrollTrack;
 BoolGuiPin hideEmoji; StringGuiPin greyedText;
 FloatGuiPin direction, headerMode, headerOpacity, headerBorderOpacity;
 FloatGuiPin headerWidth, headerHeight;
 StringGuiPin builtInHeaderColor;
 int effectiveDirection(){return numericSetting(direction.getValue(),3);}
 int effectiveHeaderMode(){return numericSetting(headerMode.getValue(),2);}
 bool headerHovered=false;
 PresetDirectionLayout geometry(){auto r=getRect();return presetDirectionLayout(r.getWidth(),r.getHeight(),effectiveHeaderMode(),effectiveDirection(),headerWidth.getValue(),headerHeight.getValue());}
 float panelWidth(){return geometry().panel.w;}
 float panelHeight(){return geometry().panel.h;}
 GmpiDrawing_API::MP1_POINT panelPoint(GmpiDrawing_API::MP1_POINT p){const auto b=geometry().panel;return {p.x-b.x,p.y-b.y};}
 bool headerHit(GmpiDrawing_API::MP1_POINT p){return effectiveHeaderMode()==1&&geometry().anchor.contains(p.x,p.y);}
 bool panelHit(GmpiDrawing_API::MP1_POINT p){return showBrowser.getValue()&&geometry().panel.contains(p.x,p.y);}
 void geometryChanged(){stopDrag();headerHovered=false;redraw();revealScroll();}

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
 float side() { return (std::min)(bounded(sidebarWidth.getValue(),60.0f,600.0f,140.0f),(std::max)(1.0f,panelWidth()*0.45f)); }
 float left() { return side()+12; }
 float bodyTop() { return 6; }
 float bodyBottom() { return (std::max)(bodyTop(),panelHeight()-24.0f); }
 int visible() { return (int)bounded((bodyBottom()-bodyTop())/rh(),1.0f,100000.0f,1.0f); }
 // Reserve a pinned row only when at least one category row also fits.
 float navTop() { return bodyBottom()-bodyTop()>=2.0f*rh()?bodyTop()+rh():bodyTop(); }
 int navVisible() { return (int)bounded((bodyBottom()-navTop())/rh(),0.0f,100000.0f,0.0f); }
 float cw() { return bounded(columnWidth.getValue(),80.0f,600.0f,180.0f); }
 int columnsVisible() { return (int)bounded((panelWidth()-6-left())/cw(),1.0f,100000.0f,1.0f); }
 float actualWidth() { return bounded((panelWidth()-6-left())/columnsVisible(),1.0f,10000000.0f,1.0f); }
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
 float trackWidth() { return (std::max)(0.0f,panelWidth()-6-left()); }
 float thumbWidth() { return maxOffset()>0?(std::min)(trackWidth(),(std::max)(12.0f,trackWidth()*columnsVisible()/(columnsVisible()+maxOffset()))):trackWidth(); }
 float thumbX() { return left()+(maxOffset()>0?(trackWidth()-thumbWidth())*offset/maxOffset():0); }
 void dragTo(float x) { float travel=trackWidth()-thumbWidth(); if(travel>0&&std::isfinite(x)) { const int next=(int)std::lround(std::clamp((x-left()-dragGrab)/travel,0.0f,1.0f)*maxOffset()); if(next!=offset){revealPending=false;offset=next;hover=-1;if(getGuiHost())invalidateRect();} } }
 void keepChanged() { if(!selecting)keepState=keepOpen.getValue(); redraw(); }
 void visibilityChanged() { if(selecting&&keepState&&!showBrowser.getValue()) return; if(!showBrowser.getValue())stopDrag(); redraw(); if(showBrowser.getValue())revealScroll(); publishOpen(); }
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
  // Refuse ambiguous/stale IDs instead of selecting the wrong sound.
  if(!getHost()||!presetListFacts(items.getValue(),id).choiceIdentity)return;
  const bool pinned=keepState;const bool close=closeOnSelect.getValue()&&!pinned;
  viewState.localChoice(id);viewState.observeIdentity(presetListFacts(items.getValue(),id).choiceIdentity);
  revealPending=false;selecting=true;choice=id;
  observeHostChoice();
  if(pinned){keepState=true;if(!keepOpen.getValue())keepOpen=true;if(!showBrowser.getValue())showBrowser=true;}
  else if(close)showBrowser=false;
  selecting=false;
  if(viewState.needsReveal())updateModel(true);else redraw();publishOpen();
 }
 void selectInit() {
  if(!listFacts.initId)return;
  const int id=*listFacts.initId;viewState.manualNavigation();selectedKey=presetFactoryAllKey();offset=0;
  updateModel(false);
  selectPreset(id);
  // The Init shortcut is intentionally separate from drawer expansion.
  revealPending=true;revealScroll();if(getGuiHost())invalidateRect();
 }
 void drawHeader(SafeMenuGraphics& g,const PresetBox& b){
  if(b.w<4||b.h<4)return;
  const bool enabled=writable.getValue()&&!greyed.getValue();
  auto brush=g.CreateSolidColorBrush(headerHovered&&enabled?tint(hoverColor.getValue(),0x292e38u,headerAlpha(headerOpacity.getValue())):tint(builtInHeaderColor.getValue(),0x22262eu,headerAlpha(headerOpacity.getValue())));
  auto edge=g.CreateSolidColorBrush(tint(borderColor.getValue(),0x383c46u,headerAlpha(headerBorderOpacity.getValue())));
  auto text=g.CreateSolidColorBrush(enabled?tint(textColor.getValue(),0xe1e5ebu):tint(greyedText.getValue(),0x777b83u));
  const float rad=bounded(radius.getValue(),0.f,(std::min)(b.w,b.h)*.5f,4.f);
  RoundedRect r(b.x+.5f,b.y+.5f,b.x+b.w-.5f,b.y+b.h-.5f,rad);
  if(headerAlpha(headerOpacity.getValue())>0)g.FillRoundedRectangle(r,brush);if(headerAlpha(headerBorderOpacity.getValue())>0)g.DrawRoundedRectangle(r,edge);
  if(b.h<12)return;
  if(showArrow.getValue()&&b.w>=26){
  const float ax=b.x+b.w-12,ay=b.y+b.h*.5f;
  float dx=0,dy=1;switch(effectiveDirection()){case 1:dy=-1;break;case 2:dx=-1;dy=0;break;case 3:dx=1;dy=0;break;default:break;}
  if(showBrowser.getValue()){dx=-dx;dy=-dy;}
  auto arrow=g.CreateSolidColorBrush(tint(categoryColor.getValue(),0x9ca9bbu));
  if(arrow.Get()){
  g.DrawLine(ax-1.5f*dx-3*dy,ay-1.5f*dy+3*dx,ax+1.5f*dx,ay+1.5f*dy,arrow,1.3f);
  g.DrawLine(ax+1.5f*dx,ay+1.5f*dy,ax-1.5f*dx+3*dy,ay-1.5f*dy-3*dx,arrow,1.3f);
  }
  }
  if(b.w>(showArrow.getValue()?34.f:14.f)){auto tf=g.menuFont(bounded(fontSize.getValue(),8.f,36.f,13.f),"Arial",getGuiHost());if(tf.Get()){tf.SetParagraphAlignment(ParagraphAlignment::Center);tf.SetWordWrapping(WordWrapping::NoWrap);g.DrawTextU(display(listFacts.choiceName.value_or(L"Presets")),tf,Rect(b.x+7,b.y,b.x+b.w-(showArrow.getValue()?24.f:7.f),b.y+b.h),text,(int32_t)DrawTextOptions::Clip);}}
 }
 int hit(GmpiDrawing_API::MP1_POINT p) {
  if(!std::isfinite(p.x)||!std::isfinite(p.y)||trackWidth()<16||bodyBottom()<=bodyTop()||p.x<6||p.x>=panelWidth()-6||p.y<6||p.y>=panelHeight()-6) return -1;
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
  initializePin(41,direction,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::geometryChanged));
  initializePin(42,headerMode,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::geometryChanged));
  initializePin(43,headerWidth,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::geometryChanged));
  initializePin(44,headerHeight,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::geometryChanged));
  initializePin(45,headerOpacity,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(46,headerBorderOpacity,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(47,builtInHeaderColor,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  initializePin(48,menuOpen);
  initializePin(49,dismissRequest,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::outsideDismiss));
  initializePin(50,showArrow,static_cast<MpGuiBaseMemberPtr2>(&AdvancedPresetBrowserGui::redraw));
  // XML defaults, even before the host sends initial pin updates.
  { const bool v=true; setPin(2,0,sizeof(v),&v); }
  { const float v=28.0f; setPin(4,0,sizeof(v),&v); }
  { const float v=13.0f; setPin(5,0,sizeof(v),&v); }
  { const float v=8.0f; setPin(6,0,sizeof(v),&v); }
  { const float v=180.0f; setPin(7,0,sizeof(v),&v); }
  { const wchar_t v[]=L"17191E"; setPin(8,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"383C46"; setPin(9,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"E1E5EB"; setPin(10,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"9CA9BB"; setPin(11,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"34445B"; setPin(12,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"292E38"; setPin(13,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"22262E"; setPin(14,0,sizeof(v)-sizeof(wchar_t),v); }
  { const float v=1.0f; setPin(15,0,sizeof(v),&v); }
  { const float v=1.0f; setPin(16,0,sizeof(v),&v); }
  { const bool v=true; setPin(19,0,sizeof(v),&v); }
  { const float v=140.0f; setPin(21,0,sizeof(v),&v); }
  { const wchar_t v[]=L"1B1E24"; setPin(23,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"303640"; setPin(24,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"24D7F2"; setPin(35,0,sizeof(v)-sizeof(wchar_t),v); }
  { const wchar_t v[]=L"24D7F2"; setPin(37,0,sizeof(v)-sizeof(wchar_t),v); }
  { const bool v=true; setPin(39,0,sizeof(v),&v); }
  { const wchar_t v[]=L"777B83"; setPin(40,0,sizeof(v)-sizeof(wchar_t),v); }
  { const float v=28.0f; setPin(44,0,sizeof(v),&v); }
  { const float v=1.0f; setPin(45,0,sizeof(v),&v); }
  { const float v=1.0f; setPin(46,0,sizeof(v),&v); }
  { const wchar_t v[]=L"22262E"; setPin(47,0,sizeof(v)-sizeof(wchar_t),v); }
  { const bool v=true; setPin(50,0,sizeof(v),&v); }
  rows.clear();
 }
 int32_t MP_STDCALL initialize() override {
  const auto result=MpGuiGfxBase::initialize();
  if(result==MP_OK){rebuild();lastDismiss=dismissRequest.getValue();outsideReady=true;if(getHost()){if(menuOpen.getValue()==showBrowser.getValue())menuOpen.sendPinUpdate();else publishOpen();}}
  return result;
 }
 int32_t MP_STDCALL measure(GmpiDrawing_API::MP1_SIZE a,GmpiDrawing_API::MP1_SIZE* out) override {
  if(!out)return MP_FAIL;
  if(!std::isfinite(a.width)||a.width<=1) a.width=560.f;
  if(!std::isfinite(a.height)||a.height<=1) a.height=280.f;
  return MpGuiGfxBase::measure(a,out);
 }
 int32_t MP_STDCALL arrange(GmpiDrawing_API::MP1_RECT r) override { stopDrag(); auto result=MpGuiGfxBase::arrange(r); clampScroll(); revealScroll(); hover=-1; if(getGuiHost())invalidateRect(); return result; }
 int32_t MP_STDCALL hitTest(GmpiDrawing_API::MP1_POINT p) override { return headerHit(p)||panelHit(p)?MP_OK:MP_UNHANDLED; }
 int32_t MP_STDCALL OnRender(GmpiDrawing_API::IMpDeviceContext* dc) override {
  if(!dc) return MP_OK;
  const auto layout=geometry(); SafeMenuGraphics g(dc);
  if(effectiveHeaderMode()==1)drawHeader(g,layout.anchor);
  if(!showBrowser.getValue())return MP_OK;
  const float w=layout.panel.w,h=layout.panel.h; if(w<16||h<16) return MP_OK;
  // Compose in SDK row-vector order: panel translation, then host transform.
  // Restore even on the early return for a very small panel.
  struct RestoreTransform { SafeMenuGraphics& g; Matrix3x2 original; bool changed; ~RestoreTransform(){if(changed)g.SetTransform(original);} } restore{g,(layout.panel.x!=0||layout.panel.y!=0)?g.GetTransform():Matrix3x2::Identity(),layout.panel.x!=0||layout.panel.y!=0};
  if(restore.changed)g.SetTransform(Matrix3x2::Translation(layout.panel.x,layout.panel.y)*restore.original);
  auto bg=g.CreateSolidColorBrush(tint(bgColor.getValue(),0x17191eu,bounded(backgroundOpacity.getValue(),0.0f,1.0f,1.0f))); auto border=g.CreateSolidColorBrush(tint(borderColor.getValue(),0x383c46u));
  auto normal=g.CreateSolidColorBrush(tint(greyed.getValue()?greyedText.getValue():textColor.getValue(),greyed.getValue()?0x777b83u:0xe1e5ebu)); auto muted=g.CreateSolidColorBrush(tint(categoryColor.getValue(),0x9ca9bbu));
  auto active=g.CreateSolidColorBrush(tint(selectedColor.getValue(),0x34445bu)); auto hoverBrush=g.CreateSolidColorBrush(tint(hoverColor.getValue(),0x292e38u)); auto header=g.CreateSolidColorBrush(tint(headerColor.getValue(),0x22262eu));
  float rad=bounded(radius.getValue(),0.0f,0.5f*(std::min)(w,h),4.0f);
  RoundedRect outer(0.5f,0.5f,w-0.5f,h-0.5f,rad); g.FillRoundedRectangle(outer,bg); g.DrawRoundedRectangle(outer,border);
  if(bodyBottom()<=bodyTop()||w<=left()+16)return MP_OK;
  auto tf=g.menuFont(bounded(fontSize.getValue(),8.0f,36.0f,13.0f),"Arial",getGuiHost()); if(tf.Get())tf.SetParagraphAlignment(ParagraphAlignment::Center);
  auto footerFormat=g.menuFont(bounded(fontSize.getValue()*0.8f,8.0f,28.0f,11.0f),"Arial",getGuiHost()); if(footerFormat.Get())footerFormat.SetParagraphAlignment(ParagraphAlignment::Center);
    auto keepOn=g.CreateSolidColorBrush(tint(keepActive.getValue(),0x24d7f2u));
  auto keepOff=g.CreateSolidColorBrush(tint(inheritColor(keepInactive,categoryColor),0x9ca9bbu));
  auto thumb=g.CreateSolidColorBrush(tint(scrollThumb.getValue(),0x24d7f2u));
  auto track=g.CreateSolidColorBrush(tint(inheritColor(scrollTrack,headerColor),0x22262eu));
  g.PushAxisAlignedClip(Rect(6,6,w-6,h-6));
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
   if(initBrush.Get()&&initText.Get()&&bottom>bodyTop()&&navRight()>6.0f){g.FillRoundedRectangle(RoundedRect(Rect(6,bodyTop(),navRight(),bottom),4),initBrush);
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
 int32_t MP_STDCALL onPointerMove(int32_t, GmpiDrawing_API::MP1_POINT p) override { if(dragging||navDragging){if(!getGuiHost()||!getCapture()){dragging=navDragging=false;return MP_UNHANDLED;}p=panelPoint(p);if(navDragging)dragNavTo(p.y);else dragTo(p.x);return MP_OK;} const bool hh=headerHit(p),ph=panelHit(p);int i=ph?hit(panelPoint(p)):-1;if(i!=hover||hh!=headerHovered){hover=i;headerHovered=hh;if(getGuiHost())invalidateRect();}return hh||ph?MP_OK:MP_UNHANDLED; }
 int32_t MP_STDCALL onPointerDown(int32_t flags,GmpiDrawing_API::MP1_POINT p) override { if(selecting||dragging||navDragging)return MP_OK; if(hitTest(p)!=MP_OK)return MP_UNHANDLED; if(!(flags&GG_POINTER_FLAG_FIRSTBUTTON)||!writable.getValue()||greyed.getValue()) return MP_OK; if(headerHit(p)){showBrowser=!showBrowser.getValue();visibilityChanged();return MP_OK;} p=panelPoint(p); if(navBar()&&std::isfinite(p.x)&&std::isfinite(p.y)&&p.x>=navTrackX()-2&&p.x<=left()-3&&p.y>=navTop()&&p.y<bodyBottom()){const auto geo=navGeometry();const float y=navTop()+geo.position;dragGrab=p.y>=y&&p.y<=y+geo.thumb?p.y-y:geo.thumb*0.5f;if(getGuiHost()&&getGuiHost()->setCapture()==MP_OK){navDragging=true;dragNavTo(p.y);}return MP_OK;} if(std::isfinite(p.x)&&std::isfinite(p.y)&&p.y>=panelHeight()-24&&p.y<panelHeight()&&p.x>=left()&&p.x<=panelWidth()-6&&maxOffset()>0){float tx=thumbX(); dragGrab=p.x>=tx&&p.x<=tx+thumbWidth()?p.x-tx:thumbWidth()*0.5f; if(getGuiHost()&&getGuiHost()->setCapture()==MP_OK){dragging=true;dragTo(p.x);}return MP_OK;} int i=hit(p); if(i==keepHit){ keepState=!keepState; keepOpen=keepState; redraw(); return MP_OK; } if(i==initHit){selectInit();return MP_OK;} if(i<=navBase){int n=navBase-i; chooseNav(n,p.x); return MP_OK;} if(i<0||i>=(int)rows.size()||rows[i].kind!=0) return MP_OK; const int id=rows[i].id;selectPreset(id);return MP_OK; }
 int32_t MP_STDCALL setHover(bool over) override { if(!over&&(hover!=-1||headerHovered)){hover=-1;headerHovered=false;if(getGuiHost())invalidateRect();} return MP_OK; }
 int32_t MP_STDCALL onPointerUp(int32_t,GmpiDrawing_API::MP1_POINT p) override { if(dragging||navDragging){stopDrag();return MP_OK;} return hitTest(p); }
 int32_t MP_STDCALL onMouseWheel(int32_t,int32_t delta,GmpiDrawing_API::MP1_POINT p) override { if(!panelHit(p))return MP_UNHANDLED; if(dragging||navDragging||!std::isfinite(p.x))return MP_OK; p=panelPoint(p);revealPending=false;int step=delta>0?-1:delta<0?1:0; if(p.x<left())navOffset=std::clamp(navOffset+step,0,navLimit());else offset=std::clamp(offset+step,0,maxOffset());hover=-1;if(getGuiHost())invalidateRect(); return MP_OK; }

};
namespace { bool registered=Register<AdvancedPresetBrowserGui>::withId(L"Pandocrator Advanced Preset Browser"); }

// Separate GUI-only state bridge. No host parameter, DSP or preset state.
class PresetBrowserToggleGui : public CheckedGuiPins<MpGuiInvisibleBase> {
 FloatGuiPin animation; BoolGuiPin value, mouseDown;
 bool syncing=false, ready=false, pressArmed=false, lastMouseDown=false;
 // A complete press/release toggles once, matching Increment3. Initial
 // Mouse Down notifications are not a click; wait for a fresh press.
 void fromMouseDown(){
  if(!ready||syncing)return;
  const bool down=mouseDown.getValue();
  if(down==lastMouseDown)return;
  lastMouseDown=down;
  if(down){pressArmed=true;return;}
  if(!pressArmed)return;
  pressArmed=false;
  syncing=true;
  value=!value.getValue();
  animation=value.getValue()?1.f:0.f;
  syncing=false;
 }
 void fromAnimation(){if(!ready||syncing)return;syncing=true;const bool on=std::isfinite(animation.getValue())&&animation.getValue()>=0.5f;value=on;animation=value.getValue()?1.f:0.f;syncing=false;}
 void fromValue(){if(!ready||syncing)return;syncing=true;animation=value.getValue()?1.f:0.f;syncing=false;}
public:
 PresetBrowserToggleGui(){initializePin(0,animation,static_cast<MpGuiBaseMemberPtr2>(&PresetBrowserToggleGui::fromAnimation));initializePin(1,value,static_cast<MpGuiBaseMemberPtr2>(&PresetBrowserToggleGui::fromValue));initializePin(2,mouseDown,static_cast<MpGuiBaseMemberPtr2>(&PresetBrowserToggleGui::fromMouseDown));}
 int32_t MP_STDCALL initialize() override {
  const auto result=MpGuiInvisibleBase::initialize();
  if(result!=MP_OK)return result;
  // The host connects GUI pins before initialize(). Never treat initial
  // values as a user click. Publish OFF even if the cached value is zero.
  syncing=true;pressArmed=false;lastMouseDown=mouseDown.getValue();
  if(value.getValue())value=false;else value.sendPinUpdate();
  if(animation.getValue()!=0.f)animation=0.f;else animation.sendPinUpdate();
  syncing=false;ready=true;
  return result;
 }
};
namespace { bool toggleRegistered=Register<PresetBrowserToggleGui>::withId(L"Pandocrator Preset Browser Toggle"); }

namespace { bool outsideLayerRegistered=Register<OutsideClickLayerGui>::withId(L"Pandocrator Preset Browser Outside Click Layer"); }
