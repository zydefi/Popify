#include <windowsx.h>
int selectedPart=5,dragPart=-1;
g::RectF bounds[8],startBox;
int handleX=0,handleY=0,startPercent=100;
void updatePercent(HWND h){
 SetDlgItemText(h,248,(to_wstring(editing.partSize[selectedPart])+L" %").c_str());
}
bool handleAt(int x,int y,int& sx,int& sy){
 auto r=bounds[selectedPart];if(r.Width<=0||r.Height<=0)return false;
 sx=x<r.X+r.Width/2?-1:1;sy=y<r.Y+r.Height/2?-1:1;
 float range=8*GetDpiForWindow(styleWindow)/96.f;
 return abs(x-(sx<0?r.X:r.GetRight()))<=range&&abs(y-(sy<0?r.Y:r.GetBottom()))<=range;
}
float zoom=1;
POINT down{};
int baseDX,baseDY;
void drawModel(HDC target,int width,int height){
 Card a{currentTrack(editing),editing,true,previewVolume<0?-2:previewVolume};
 if(!a.song.duration){a.song.duration=1;a.song.position=0;a.song.stamp=GetTickCount64();}
 g::Bitmap frame(width,height);
 {g::Graphics b(&frame);b.Clear(editing.dark?0xff13181e:0xfff1f5f4);
 zoom=min((width-8.f)/cardWidth(editing),(height-8.f)/cardHeight(a));
 float ox=(width-cardWidth(editing)*zoom)/2,oy=(height-cardHeight(a)*zoom)/2;
 b.TranslateTransform(ox,oy);b.ScaleTransform(zoom,zoom);render(b,a);b.ResetTransform();
 for(int i=0;i<8;i++){
 auto box=a.parts[i];
 if((i==1&&(editing.shape==2||editing.shape==3||editing.shape==5))||(i==3&&!editing.artist)||(i>=5&&!editing.progress))box={};
 bounds[i]={ox+box.X*zoom,oy+box.Y*zoom,box.Width*zoom,box.Height*zoom};
 if(i==selectedPart&&box.Width>0){
 auto r=bounds[i];g::Pen edge(0xff32ce9b,1.8f);g::SolidBrush dot(0xff37e0a6);
 b.DrawRectangle(&edge,r);
 for(auto x:{r.X,r.GetRight()})for(auto y:{r.Y,r.GetBottom()})b.FillEllipse(&dot,x-4,y-4,8.f,8.f);}
 }}
 g::Graphics dc(target);dc.DrawImage(&frame,0,0);
}
int partAt(int x,int y){
 if(bounds[selectedPart].Contains(float(x),float(y)))return selectedPart;
 for(int i=7;i>=0;i--)if(bounds[i].Contains(float(x),float(y)))return i;
 return -1;
}
void movePart(HWND view,int dx,int dy){
 int i=selectedPart;
 editing.dx[i]=clamp(dx,-1200,1200);editing.dy[i]=clamp(dy,-480,480);
 InvalidateRect(view,nullptr,FALSE);
 for(auto win:cards){
 auto a=(Card*)GetWindowLongPtr(win,GWLP_USERDATA);
 if(a){a->c=editing;redrawPopup(win);}}
}
LRESULT CALLBACK modelProc(HWND h,UINT msg,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
 int x=GET_X_LPARAM(l),y=GET_Y_LPARAM(l);
 if(msg==WM_GETDLGCODE)return DLGC_WANTARROWS;
 if(msg==WM_SETCURSOR){
 POINT p;GetCursorPos(&p);ScreenToClient(h,&p);
 int sx,sy;bool grip=handleAt(p.x,p.y,sx,sy);
 SetCursor(LoadCursor(nullptr,grip?(sx==sy?IDC_SIZENWSE:IDC_SIZENESW):partAt(p.x,p.y)>=0?IDC_SIZEALL:IDC_ARROW));return TRUE;}
 if(msg==WM_LBUTTONDOWN){
 int sx,sy;bool grip=handleAt(x,y,sx,sy);
 int i=grip?selectedPart:partAt(x,y);if(i<0)return 0;
 handleX=grip?sx:0;handleY=grip?sy:0;
 startPercent=editing.partSize[i];startBox=bounds[i];
 selectedPart=dragPart=i;SetFocus(h);SetCapture(h);down={x,y};
 baseDX=editing.dx[i];baseDY=editing.dy[i];
 SendDlgItemMessage(GetParent(h),241,CB_SETCURSEL,i,0);updatePercent(GetParent(h));
 InvalidateRect(h,nullptr,FALSE);return 0;}
 if((msg==WM_MOUSEMOVE||msg==WM_LBUTTONUP)&&dragPart>=0){
 if(handleX){
 float dx=float(x-down.x)*handleX,dy=float(y-down.y)*handleY;
 float width=max(startBox.Width,40.f),height=max(startBox.Height,40.f);
 float ratio=(dx*width+dy*height)/(width*width+height*height);
 int percent=clamp(int(round(startPercent*(1+ratio))),50,200);
 if(percent!=editing.partSize[selectedPart]){
 editing.partSize[selectedPart]=percent;updatePercent(GetParent(h));
 float delta=(float(percent)/startPercent-1)/zoom;
 movePart(h,baseDX-(handleX<0?int(round(startBox.Width*delta)):0),baseDY-(handleY<0?int(round(startBox.Height*delta)):0));}
 }else movePart(h,baseDX+int(round((x-down.x)/zoom)),baseDY+int(round((y-down.y)/zoom)));
 if(msg==WM_LBUTTONUP){dragPart=-1;ReleaseCapture();}
 return 0;}
 if(msg==WM_CAPTURECHANGED)dragPart=-1;
 if(msg==WM_KEYDOWN&&w>=VK_LEFT&&w<=VK_DOWN){
 movePart(h,editing.dx[selectedPart]+(w==VK_RIGHT)-(w==VK_LEFT),editing.dy[selectedPart]+(w==VK_DOWN)-(w==VK_UP));return 0;}
 return DefSubclassProc(h,msg,w,l);
}
