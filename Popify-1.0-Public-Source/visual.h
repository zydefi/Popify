#include <gdiplus.h>
#pragma comment(lib,"gdiplus.lib")
namespace g=Gdiplus;
#include "cover.h"
struct Track{
 wstring title,artist;
 bool playing=false;
 double position=0,duration=0;
 ULONGLONG stamp=GetTickCount64();
 Cover cover{};
 bool session=false;int issue=-1;
 double elapsed()const{return clamp(position+(playing?(GetTickCount64()-stamp)/1000.:0),0.,duration);}
};
Track last;
#include "status.h"
ULONGLONG longSince=0;int previewVolume=-1;
int volume(int delta,int* before=nullptr);
int mixerLevel(){try{return volume(0);}catch(...){return -1;}}
#include "surface.h"
struct Card{Track song;Config c;bool music;int level=-1;
 ULONGLONG born=GetTickCount64();
 mutable g::RectF parts[8]{};
 mutable float travel=0,fontSize=22;
  mutable UINT life=0;
 int baseY=0,baseX=0;
 float initial=-1;
 ULONGLONG changed=0;
 unique_ptr<PopupFrame> frame{};
 float shown()const{
 if(initial<0)return float(level);
 float t=min(1.f,float(GetTickCount64()-changed)/160.f);
 return level+(initial-level)*(1-t)*(1-t);
 }
};
void popupAlpha(HWND h,BYTE alpha){
 auto a=(Card*)GetWindowLongPtr(h,GWLP_USERDATA);
 if(a&&a->frame){a->frame->alpha=alpha;a->frame->present(h);}
}
bool paintPopup(HWND h,Card& a,int width=0,int height=0);
void redrawPopup(HWND h){
 if(auto a=(Card*)GetWindowLongPtr(h,GWLP_USERDATA))paintPopup(h,*a);
}
#include "placement.h"
vector<HWND> cards;
ULONGLONG appearStart;
void appear(){
 if(!appearStart||cards.empty())return;
 auto first=(Card*)GetWindowLongPtr(cards.front(),GWLP_USERDATA);
 double t=min(1.,double(GetTickCount64()-appearStart)/first->c.fadeMs);
 double remain=pow(1-t,3);
 for(HWND h:cards){auto a=(Card*)GetWindowLongPtr(h,GWLP_USERDATA);
 popupAlpha(h,BYTE(opacity(a->c)*(1-remain)));
 double x=0,y=0;
 switch(a->c.animation){
 case 2:y=38*remain;break;
 case 3:y=-38*remain;break;
 case 4:x=-72*remain;break;
 case 5:x=72*remain;break;
 case 6:y=40*cos(t*10)*pow(1-t,2);break;
 case 7:x=-62*remain;y=-24*sin(t*3.14159265);break;
 case 8:x=48*cos(t*12)*pow(1-t,2);break;}
 if(a->c.animation>=2)SetWindowPos(h,nullptr,a->baseX+int(x),a->baseY+int(y),0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
 }
 if(t>=1){KillTimer(host,6);appearStart=0;}
}
ULONGLONG fadeStart;
void hide(){appearStart=0;KillTimer(host,6);fadeStart=0;KillTimer(host,5);KillTimer(host,4);KillTimer(host,2);KillTimer(host,3);for(auto h:cards)DestroyWindow(h);cards.clear();}
void fade(){
 if(!fadeStart)return;
 double t=double(GetTickCount64()-fadeStart)/cfg.fadeMs;
 if(t>=1){hide();return;}
 BYTE alpha=BYTE(opacity(cfg)*(1-t*t*(3-2*t)));
 for(auto h:cards)popupAlpha(h,alpha);
}
wstring clockText(double seconds){
 int n=int(seconds);return to_wstring(n/60)+L":"+(n%60<10?L"0":L"")+to_wstring(n%60);
}
void roundBox(g::Graphics& b,g::Brush& brush,float x,float y,float w,float h,float r){
 if(r<=0){b.FillRectangle(&brush,x,y,w,h);return;}
 g::GraphicsPath p;float d=2*r;
 p.AddArc(x,y,d,d,180,90);p.AddArc(x+w-d,y,d,d,270,90);p.AddArc(x+w-d,y+h-d,d,d,0,90);p.AddArc(x,y+h-d,d,d,90,90);p.CloseFigure();b.FillPath(&brush,&p);
}
void label(g::Graphics& b,wstring const& text,float x,float y,float width,float size,DWORD color,bool bold=false,g::StringAlignment align=g::StringAlignmentNear){
 g::Font font(L"Segoe UI",size,bold?g::FontStyleBold:0,g::UnitPixel);
 g::SolidBrush ink(color);g::StringFormat f;
 f.SetFormatFlags(g::StringFormatFlagsNoWrap);f.SetTrimming(g::StringTrimmingEllipsisCharacter);f.SetAlignment(align);
 b.DrawString(text.c_str(),-1,&font,g::RectF(x,y,width,size*1.65f),&f,&ink);
}
constexpr PCWSTR shapes[]={finnish::classic,finnish::minimal,finnish::pill,finnish::compact,finnish::album,finnish::island,finnish::vinyl,finnish::sidebar};
constexpr int widths[]={404,370,420,336,300,438,416,282};
constexpr int heights[]={144,118,110,110,378,114,144,445};
int cardWidth(Config c){return c.size==3?c.width:widths[c.shape]*MulDiv(8+c.size*2,GetDpiForSystem(),96)/10;}
int cardHeight(Card const& a){return a.c.size==3?a.c.height:MulDiv(cardWidth(a.c),heights[a.c.shape],widths[a.c.shape]);}
void titleLine(g::Graphics& b,Card const& a,bool artist,float available,DWORD ink){
 const auto& text=a.song.title;
 g::StringFormat format(g::StringFormat::GenericTypographic());
 format.SetFormatFlags(g::StringFormatFlagsNoWrap|g::StringFormatFlagsNoClip);
 auto measure=[&](float size){
 g::Font f(a.c.theme==39?L"Georgia":a.c.theme==40||a.c.theme==41?L"Consolas":L"Segoe UI",size,g::FontStyleBold,g::UnitPixel);
 g::RectF box;
 b.MeasureString(text.c_str(),-1,&f,g::PointF(0,0),&format,&box);
 return box.Width+4;
 };
 float size=22,extent=measure(size);
 int mode=a.c.titles;
 if(extent>available&&mode!=2){
 float limit=mode==1?11.f:16.f;
 size=max(limit,floorf(size*(available-4)/extent));
 extent=measure(size);
 while(extent>available&&size>limit){size-=1;extent=measure(size);}
 }
 a.fontSize=size;
 a.travel=mode==1?0.f:max(0.f,extent-available);
 a.life=max(UINT(a.c.durationMs),a.travel>0?UINT(1300+ceil(a.travel*9)):0u);
 float y=(artist?36.f:43.f)+(22-size)*.66f;
 if(mode==1&&extent>available){
 label(b,text,-2,y,available+2,size,ink,true);return;}
 float fraction=0;
 if(a.travel>0)fraction=clamp((float((GetTickCount64()-a.born)%((a.c.pinned||previewing)?a.life+850:0xffffffffu))-600.f)/(a.life-1200.f),0.f,1.f);
 auto saved=b.Save();
 b.SetClip(g::RectF(-1,y-2,available+1,36),g::CombineModeIntersect);
 g::Font font(a.c.theme==39?L"Georgia":a.c.theme==40||a.c.theme==41?L"Consolas":L"Segoe UI",size,g::FontStyleBold,g::UnitPixel);g::SolidBrush color(ink);
 b.DrawString(text.c_str(),-1,&font,g::PointF(-a.travel*fraction,y),&format,&color);
 b.Restore(saved);
}
#include "themes.h"
void render(g::Graphics& b,Card const& a,bool layered=false){
 b.SetSmoothingMode(g::SmoothingModeAntiAlias);b.SetTextRenderingHint(g::TextRenderingHintAntiAliasGridFit);
 int t=a.c.theme;auto &s=a.song;
 bool bar=a.music&&a.c.progress&&s.duration>0;
 float w=float(cardWidth(a.c)),h=float(cardHeight(a));
 int shape=a.c.shape;
 bool tall=(shape==4||shape==7)&&h>=225&&a.c.art;
 bool compactLayout=shape==2||shape==3||shape==5;
 float scale=min({w/340.f,h/(compactLayout?110.f:144.f),2.f});
 if(tall)scale=min(1.45f,w/290.f);
 float footer=a.c.progress?34*scale:0;
 float row=h-footer;
 float margin=max(18*scale,float(a.c.radius)*.42f);
 float side=(a.c.art&&shape!=1)?(a.c.size==3?min({float(a.c.cover),row-16,w-158*scale}):min(78*scale,row-16)):0;
 if(shape==6&&side>0&&a.c.size!=3)side=min(row-12,96*scale);
 if(shape==3)side=min(side,53*scale);
 if(shape==5)side=min(side,58*scale);
 float top=round((row-side)/2),artX=margin;
 float left=side>0?margin+side+16*scale:margin;
 if(shape==1)left+=18*scale;
 float center=row/2;
 if(tall){
 side=max(0.f,min({w-2*margin,row-118*scale,a.c.size==3?float(a.c.cover):w}));
 top=margin;artX=(w-side)/2;left=margin;
 center=(row+side+top)/2;}
 float textWidth=w-left-margin-40*scale;
 auto palette=themes[t];
 DWORD highlight=0xff000000u|(t==4?a.c.rgb[2]:palette.accent);
 DWORD ink=t==4?0xff000000u|a.c.rgb[3]:palette.light?0xff15241f:0xfff9fbfc;
 DWORD sub=t==4?0xff000000u|a.c.rgb[4]:palette.light?0xff40505a:0xffc1cbd0;
 auto place=[&](int i,float x,float y,float width,float height){
 float px=clamp(x+a.c.dx[i],0.f,max(0.f,w-width)),py=clamp(y+a.c.dy[i],0.f,max(0.f,h-height));
 a.parts[i]=g::RectF(px,py,width,height);
 return g::PointF(px-x,py-y);};
 float radius=min(float(a.c.radius),min(w,h)/2);
 auto bgState=b.Save();
 if(layered)b.SetSmoothingMode(g::SmoothingModeNone);
 background(b,a.c,w,h,layered?0.f:radius);
 b.Restore(bgState);
 g::SolidBrush accent(highlight),white(t==4?0xff000000u|a.c.rgb[5]:highlight);
 if(t==37){g::SolidBrush metal(0xff889299);for(float x:{12.f,w-12})for(float y:{12.f,h-12})b.FillEllipse(&metal,x-2,y-2,4.f,4.f);}
 if(t==38||t==43){int i=0;for(auto col:{0xffe78625,0xffd84924,0xff962133}){
 g::SolidBrush stripe(col);b.FillRectangle(&stripe,w*.61f+i*4,7.f+i*3,w*.21f-i*4,2.7f);i++;}}
 if(t==39||t==40){g::Pen line(highlight,1.3f);for(float x:{13.f,w-13})for(float y:{11.f,h-11}){
 b.DrawLine(&line,x,y,x+(x>w/2?-14:14),y);b.DrawLine(&line,x,y,x,y+(y>h/2?-8:8));}}
 if(t==40||t==41){g::Pen ticks(0x739ddfff,1);for(int i=1;i<23;i++)b.DrawLine(&ticks,w*i/24,h-5,w*i/24,h-5-(i%4?2:5));}
 auto factor=[&](int i){return a.c.partSize[i]*.01f;};
 side=min(side*factor(0),min(w,h));
 auto coverOffset=place(0,artX,top,side,side);artX+=coverOffset.X;top+=coverOffset.Y;
 if(shape==1){roundBox(b,accent,margin,row*.28f,4*scale,row*.44f,2*scale);}
 if(shape==5){roundBox(b,accent,w/2-24*scale,5,48*scale,3*scale,1.5f*scale);}
 if(side>0&&shape==6){
 g::SolidBrush disk(0xff14151a);g::Pen groove(0xff383a40,1.2f);
 b.FillEllipse(&disk,artX,top,side,side);
 for(float i=2;i<side*.23f;i+=4)b.DrawEllipse(&groove,artX+i,top+i,side-2*i,side-2*i);
 artX+=side*.22f;top+=side*.22f;side*=.56f;}
 if(side>0){
 auto base=b.Save();b.TranslateTransform(round(artX),top);b.ScaleTransform(side/78,side/78);b.TranslateTransform(-18,-16);

 
 auto saved=b.Save();g::GraphicsPath clip;
 if(shape==2||shape==6)clip.AddEllipse(18,16,78,78);else{clip.AddArc(18,16,26,26,180,90);clip.AddArc(70,16,26,26,270,90);clip.AddArc(70,68,26,26,0,90);clip.AddArc(18,68,26,26,90,90);clip.CloseFigure();}b.SetClip(&clip);

 if(s.cover){
 b.SetInterpolationMode(g::InterpolationModeHighQualityBicubic);
 b.DrawImage(s.cover.get(),18,16,78,78);
 }else{
 g::SolidBrush placeholder(0xff24323b);b.FillRectangle(&placeholder,18,16,78,78);
 static g::Bitmap mark(appIcon(96));b.DrawImage(&mark,27,25,60,60);
 }
 b.Restore(saved);b.Restore(base);}
 float textTop=center-(compactLayout?61:55)*scale;
 auto textPart=[&](int i,float y,float wid,float ht){
 float unit=scale*factor(i);
 auto delta=place(i,left,textTop+y*scale,min(w,wid*factor(i)),ht*unit);
 auto state=b.Save();b.TranslateTransform(left+delta.X,textTop+delta.Y+y*(scale-unit));b.ScaleTransform(unit,unit);return state;};
 auto textState=textPart(1,16,104*scale,19);
 if(!compactLayout){
 if(a.music&&!s.playing&&!s.title.empty()&&s.issue<0){b.FillRectangle(&accent,2,22,3,11);b.FillRectangle(&accent,8,22,3,11);}
 else{int k=0;for(int n:{6,13,9,15,7}){b.FillRectangle(&accent,1+4*k++,28-n/2,2,n);}}
 label(b,a.music&&s.issue<0?(s.playing?(a.c.english?L"PLAYING":finnish::playingLabel):(a.c.english?L"PAUSED":finnish::pausedLabel)):L"SPOTIFY",25,18,104,12,highlight,true);}
 else if(!s.playing){b.FillRectangle(&accent,0,21,3,10);b.FillRectangle(&accent,6,21,3,10);}
 b.Restore(textState);
 bool artist=a.c.artist!=0;
 textState=textPart(2,artist?36.f:43.f,textWidth,30);
 titleLine(b,a,artist,a.parts[2].Width/(scale*factor(2)),ink);
 b.Restore(textState);
 textState=textPart(3,67,textWidth,21);
 if(artist||s.issue>=0)label(b,s.artist,-2,67,a.parts[3].Width/(scale*factor(3))+2,15,sub);
 b.Restore(textState);
 if(a.level>=0||a.level==-2){
 float origin=w-margin-36*scale,y=center-(compactLayout?28:36)*scale;
 float regular=scale;scale*=factor(4);
 float full=(compactLayout?38:52)*scale;
 auto meter=place(4,origin,y,42*scale,full+22*scale);
 float x=origin+21*scale+meter.X;y+=meter.Y;
 float filled=full*clamp(a.shown(),0.f,100.f)/100.f;
 g::SolidBrush track((sub&0xffffff)|0x44000000);
 if(t==37||t==41){for(int i=0;i<10;i++)b.FillRectangle(i*10<a.shown()?&accent:&track,x-6*scale,y+(9-i)*full/10,12*scale,full*.075f);}
 else{
 roundBox(b,track,x-3*scale,y,6*scale,full,3*scale);
 if(filled>0)roundBox(b,accent,x-3*scale,y+full-filled,6*scale,filled,min(3*scale,filled/2));}
 label(b,a.level==-2?L"—":to_wstring(a.level)+L"%",x-25*scale,y+full+5*scale,50*scale,12*scale,sub,true,g::StringAlignmentCenter);
 scale=regular;
 }
 if(bar){
 double pos=s.elapsed();
 float y=h-24*scale;
 for(int i:{6,7}){
 float unit=scale*factor(i);
 float tx=i==6?margin:w-margin-50*unit,ty=y+2*scale-9*unit;
 auto shift=place(i,tx,ty,50*unit,19*unit);
 label(b,s.issue>=0?L"–:––":i==6?clockText(pos):L"−"+clockText(ceil(s.duration-pos)),tx+shift.X,ty+shift.Y,50*unit,13*unit,sub,false,i==6?g::StringAlignmentNear:g::StringAlignmentFar);
 }
 float x=margin+50*scale*factor(6),unit=scale*factor(5);
 float len=clamp((w-x-margin-50*scale*factor(7))*factor(5),12*unit,w-10*unit);
 auto progress=place(5,x-5*scale,y-8*scale,len+10*unit,20*unit);
 x+=progress.X+5*(unit-scale);y+=progress.Y+8*(unit-scale);
 float end=x+len*float(pos/s.duration);
 g::SolidBrush rail((sub&0xffffff)|0x55000000);
 roundBox(b,rail,x,y,len,4*unit,2*unit);
 if(end>x+4*unit)roundBox(b,white,x,y,end-x,4*unit,2*unit);
 b.FillEllipse(&white,end-5*unit,y-3*unit,10*unit,10*unit);
 }
 if(a.c.pattern!=noBorder&&a.c.stroke100>0){
 float stroke=a.c.stroke100*.01f;
 DWORD color=a.c.pattern?0xff000000u|a.c.outline:themeEdge(a.c);
 auto state=b.Save();b.SetPixelOffsetMode(g::PixelOffsetModeHalf);
 // Center the stroke half its width inside the card on all four sides.
 g::Pen edge(color,stroke);
 if(a.c.pattern==2||a.c.pattern==3){
 edge.SetDashStyle(a.c.pattern==2?g::DashStyleDash:g::DashStyleDot);
 edge.SetDashCap(g::DashCapRound);}
 float inset=stroke*.5f,d=max(0.f,2*radius-stroke);
 if(d>0){
 g::GraphicsPath path;
 path.AddArc(inset,inset,d,d,180.f,90.f);
 path.AddArc(w-inset-d,inset,d,d,270.f,90.f);
 path.AddArc(w-inset-d,h-inset-d,d,d,0.f,90.f);
 path.AddArc(inset,h-inset-d,d,d,90.f,90.f);path.CloseFigure();
 b.DrawPath(&edge,&path);
 }else b.DrawRectangle(&edge,inset,inset,w-stroke,h-stroke);
 b.Restore(state);}
}
bool paintPopup(HWND h,Card& a,int w,int ht){
 if(!w||!ht){RECT box{};GetClientRect(h,&box);w=box.right;ht=box.bottom;}
 if(!a.frame||!a.frame->resize(w,ht))return false;
 float scale=min(float(w)/cardWidth(a.c),float(ht)/cardHeight(a));
 {
 g::Bitmap bitmap(w,ht,w*4,PixelFormat32bppPARGB,a.frame->pixels);
 g::Graphics b(&bitmap);b.Clear(0);
 b.TranslateTransform((w-cardWidth(a.c)*scale)/2,(ht-cardHeight(a)*scale)/2);
 b.ScaleTransform(scale,scale);render(b,a,true);b.ResetTransform();
 if(previewing){
 g::Pen pen(0xff9caea9,2.f);for(int d:{12,18})b.DrawLine(&pen,w-d,ht-7,w-7,ht-d);}
 }
 a.frame->corners(a.c.radius*scale);
 return a.frame->present(h);
}
void drawCard(HDC dc,RECT r,Card const& a,bool preview){
 int w=r.right-r.left,h=r.bottom-r.top;
 g::Bitmap bitmap(w,h);g::Graphics b(&bitmap);b.Clear(preview?(a.c.dark?0xff13181e:0xfff1f5f4):0xff172726);
 float scale=min(float(w)/cardWidth(a.c),float(h)/cardHeight(a));
 b.TranslateTransform((w-cardWidth(a.c)*scale)/2,(h-cardHeight(a)*scale)/2);
 b.ScaleTransform(scale,scale);render(b,a);g::Graphics target(dc);target.DrawImage(&bitmap,int(r.left),int(r.top));
}
LRESULT CALLBACK paint(HWND h,UINT msg,WPARAM w,LPARAM l){
 auto a=(Card*)GetWindowLongPtr(h,GWLP_USERDATA);
 if(msg==WM_NCCREATE)SetWindowLongPtr(h,GWLP_USERDATA,(LONG_PTR)((CREATESTRUCT*)l)->lpCreateParams);
 if(msg==WM_NCDESTROY){SetWindowLongPtr(h,GWLP_USERDATA,0);delete a;return DefWindowProc(h,msg,w,l);}
 if(msg==WM_NCHITTEST)return previewing?HTCLIENT:HTTRANSPARENT;
 if(msg==WM_MOUSEACTIVATE)return MA_NOACTIVATE;
 if(msg==WM_LBUTTONDOWN&&previewing&&appearStart){appearStart=GetTickCount64()-3100;appear();}
 if(a&&dragEvent(h,msg))return TRUE;
 if(msg==WM_PAINT&&a){
 PAINTSTRUCT ps{};BeginPaint(h,&ps);EndPaint(h,&ps);
 paintPopup(h,*a);return 0;}
 return DefWindowProc(h,msg,w,l);
}
void displayCard(Track song,Config c,bool music=true,int level=-1,bool animate=true){
 if(!previewing&&!cfg.popups)return;
 if(music&&song.issue<0&&level<0)level=mixerLevel();
 hide();auto v=displays();if(v.empty())return;
 if(c.screen>(int)v.size())c.screen=1;
 for(int i=0;i<(int)v.size();i++){
 if(c.screen&&i+1!=c.screen)continue;
 auto r=v[i].area;
 int u=MulDiv(8+c.size*2,GetDpiForSystem(),96);
 int width=min(cardWidth(c),int(r.right-r.left)-4*u),height=min(cardHeight({song,c,music}),int(r.bottom-r.top)-4*u);
 int x=c.pos%2?r.left+2*u:r.right-width-2*u;
 int y=c.pos>=2?r.top+2*u:r.bottom-height-2*u;
 if(c.pos==4){x=r.left+min(c.x,int(r.right-r.left)-width);y=r.top+min(c.y,int(r.bottom-r.top)-height);}
 HWND h=CreateWindowEx(WS_EX_LAYERED|(previewing?0:WS_EX_TRANSPARENT)|WS_EX_TOOLWINDOW|WS_EX_TOPMOST|WS_EX_NOACTIVATE,L"PopifyCard",L"",WS_POPUP,x,y,width,height,nullptr,nullptr,app,new Card{song,c,music,level});
 if(!h)continue;

 auto created=(Card*)GetWindowLongPtr(h,GWLP_USERDATA);
 created->baseY=y;created->baseX=x;
 if(previewing&&longSince)created->born=longSince;
 created->frame=make_unique<PopupFrame>();created->frame->alpha=animate&&c.animation?1:opacity(c);if(!paintPopup(h,*created)){DestroyWindow(h);continue;}
 SetWindowPos(h,HWND_TOPMOST,x,y,width,height,SWP_NOACTIVATE|SWP_SHOWWINDOW);
 UpdateWindow(h);cards.push_back(h);}
 UINT life=c.durationMs;bool scroll=false;
 for(HWND h:cards){
 auto a=(Card*)GetWindowLongPtr(h,GWLP_USERDATA);
 if(a){if(song.playing)life=max(life,a->life);scroll=scroll||a->travel>0;}}
 if(animate&&c.animation){appearStart=GetTickCount64();SetTimer(host,6,16,nullptr);}
 if(!previewing&&!(music&&c.pinned))SetTimer(host,2,life+(animate&&c.animation?c.fadeMs:0),nullptr);
 if(scroll)SetTimer(host,3,33,nullptr);
 else if(music&&song.playing&&song.duration>0&&c.progress)SetTimer(host,3,c.pinned?500:250,nullptr);
}
void animateVolume(int before,int target){
 if((!previewing&&!cfg.popups)||last.title.empty())return;
 bool reuse=!cards.empty();
 for(auto h:cards){
 auto a=(Card*)GetWindowLongPtr(h,GWLP_USERDATA);
 if(!a||!a->music||a->song.title!=last.title||a->song.artist!=last.artist)reuse=false;
 }
 if(previewing){
 previewVolume=target;
 if(dlg)InvalidateRect(GetDlgItem(dlg,140),nullptr,FALSE);
 if(styleWindow)InvalidateRect(GetDlgItem(styleWindow,240),nullptr,FALSE);
 }else if(!reuse){auto c=cfg;c.durationMs=c.timesMs[3];displayCard(last,c,true,before<0?target:before);}
 KillTimer(host,4);fadeStart=0;
 UINT remaining=cfg.timesMs[3];
 for(auto h:cards){
 auto a=(Card*)GetWindowLongPtr(h,GWLP_USERDATA);if(!a)continue;
 a->initial=a->shown();a->level=target;a->changed=GetTickCount64();


 if(!appearStart)popupAlpha(h,opacity(a->c));
 redrawPopup(h);
 }
 if(!previewing&&!cfg.pinned)SetTimer(host,2,remaining+(appearStart?UINT(max(0LL,(long long)cfg.fadeMs-(long long)(GetTickCount64()-appearStart))):0),nullptr);SetTimer(host,5,16,nullptr);
}
void previewCard(Config c,bool animate=false){
 if(dragged)return;
 previewVolume=last.title.empty()?-1:mixerLevel();
 displayCard(currentTrack(c),c,true,previewVolume,animate);
}
void show(wstring title,wstring artist,Config c){if(previewing||cfg.pinned)return;displayCard({title,artist},c,false);}
