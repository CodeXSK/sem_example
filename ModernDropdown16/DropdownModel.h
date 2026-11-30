#pragma once
#include <algorithm>
#include <cmath>
#include <string>
#include <vector>
#include <unordered_map>
#include "SafePresetInput.h"
#include "PresetDisplay.h"
namespace dropdown {
inline float bounded(float v,float lo,float hi,float fallback){return std::isfinite(v)?std::clamp(v,lo,hi):fallback;}
struct Entry {int id; std::wstring name; enum_entry_type type; bool unique=false; bool selectable() const {return type==enum_entry_type::Normal&&unique;} };
inline std::vector<Entry> parse(const std::wstring& s){
 std::vector<enum_entry> parsed; if(!parsePresetInput(s,parsed))return {};
 std::unordered_map<int,int> counts;for(const auto& e:parsed)if(e.getType()==enum_entry_type::Normal)++counts[e.value];
 std::vector<Entry> result;result.reserve(parsed.size());
 for(auto& e:parsed){const auto type=e.getType();if(type==enum_entry_type::SubMenuEnd||type==enum_entry_type::Break)continue;
  if(type==enum_entry_type::SubMenu||type==enum_entry_type::Separator){e.text.erase(0,4);const auto a=e.text.find_first_not_of(L" \t");e.text=a==std::wstring::npos?L"":e.text.substr(a);}
  result.push_back({e.value,std::move(e.text),type,type==enum_entry_type::Normal&&counts[e.value]==1});}
 return result;
}
struct Box {float x=0,y=0,w=0,h=0;bool contains(float px,float py)const{return std::isfinite(px)&&std::isfinite(py)&&w>0&&h>0&&px>=x&&py>=y&&px<x+w&&py<y+h;}};
struct Layout {
 Box header, panel, body, track; int rows=0,cols=0,majorCount=0,capacity=0,limit=0,offset=0,count=0; bool horizontal=true;
 float row=0,col=0,thumb=0,thumbPos=0;
 int index(int r,int c)const{if(r<0||r>=rows||c<0||c>=cols)return -1;const int64_t i=horizontal?static_cast<int64_t>(c+offset)*rows+r:static_cast<int64_t>(r+offset)*cols+c;return i>=0&&i<count?static_cast<int>(i):-1;}
 int hit(float x,float y)const {if(!body.contains(x,y)||row<=0||col<=0)return -1;return index(static_cast<int>((y-body.y)/row),static_cast<int>((x-body.x)/col));}
 int reveal(int index)const {if(index<0||index>=count||rows<=0||cols<=0)return offset;const int m=horizontal?index/rows:index/cols;return std::clamp(m<offset?m:m>=offset+capacity?m-capacity+1:offset,0,limit);}
 int drag(float p,float grab)const{const float length=horizontal?track.w:track.h;const float travel=length-thumb; if(!std::isfinite(p)||!std::isfinite(grab)||travel<=0||limit<=0)return offset;return static_cast<int>(std::lround(std::clamp((p-grab)/travel,0.f,1.f)*static_cast<double>(limit)));}
};
inline Layout layout(float w,float h,bool header,float headerHeight,float headerWidth,float rowHeight,float columnWidth,int maxRows,int maxCols,bool horizontal,int count,int offset,int direction=0){
 Layout l; l.horizontal=horizontal;l.count=std::clamp(count,0,65536); if(!std::isfinite(w)||!std::isfinite(h)||w<4||h<4||w>1e6f||h>1e6f)return l;
 const float rh=bounded(rowHeight,10,1000,28),cw=bounded(columnWidth,12,1e5f,180);
 const bool upward=header&&direction==1, leftward=header&&direction==2, rightward=header&&direction==3;
 const bool sideways=leftward||rightward;
 const float hh=header?(std::min)(h,bounded(headerHeight,12,1000,28)):0;
 // Sideways menus need room beside the header; auto width reserves at least half.
 const float autoWidth=sideways?(std::min)(cw,w*.5f):w;
 const float hw=headerWidth>0?(std::min)(w,bounded(headerWidth,1,1e6f,autoWidth)):autoWidth;
 if(header)l.header={leftward?w-hw:0,upward?h-hh:0,hw,hh};
 const float top=header&&!upward&&!sideways?hh+2:0;
 const float bottom=upward?h-hh-2:h;
 const float left=rightward?hw+2:0;
 const float right=leftward?w-hw-2:w;
 if(bottom-top<12||right-left<12)return l; l.panel={left,top,right-left,bottom-top};
 auto fit=[&](float bw,float bh){l.rows=bh>=10?(std::max)(1,static_cast<int>(bh/rh)):0;l.cols=bw>=12?(std::max)(1,static_cast<int>(bw/cw)):0;
  if(maxRows>0)l.rows=(std::min)(l.rows,maxRows);if(maxCols>0)l.cols=(std::min)(l.cols,maxCols);
  l.rows=(std::min)(l.rows,65536);l.cols=(std::min)(l.cols,65536);
  // Avoid overflow and needless painting of empty cells.
  const int cap=(std::max)(1,l.count);l.rows=(std::min)(l.rows,cap);l.cols=(std::min)(l.cols,cap);
  const int minor=horizontal?l.rows:l.cols;l.capacity=horizontal?l.cols:l.rows;l.majorCount=minor>0?(l.count+minor-1)/minor:0;l.limit=(std::max)(0,l.majorCount-l.capacity);
  if(minor<=0||l.capacity<=0){l.rows=l.cols=l.capacity=l.limit=0;}
 };
 float bw=right-left-12,bh=bottom-top-12;fit(bw,bh); if(l.limit>0){if(horizontal)bh-=10;else bw-=10;fit(bw,bh);}
 if(l.rows<=0||l.cols<=0)return l;
 l.row=(std::min)(rh,bh/l.rows);l.col=bw/l.cols; l.body={left+6,top+6,bw,l.row*l.rows};l.offset=std::clamp(offset,0,l.limit);
 if(l.limit>0){l.track=horizontal?Box{left+6,bottom-9,bw,6}:Box{right-9,top+6,6,bh};const float length=horizontal?l.track.w:l.track.h;
  l.thumb=(std::min)(length,(std::max)(12.f,length*static_cast<float>(l.capacity)/l.majorCount));l.thumbPos=(length-l.thumb)*static_cast<float>(l.offset)/l.limit;}
 return l;
}
}
