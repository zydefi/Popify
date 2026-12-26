Config draft,editing;
bool previewing=false;
HWND styleWindow=nullptr;
HWND dragged=nullptr;
POINT anchor{};
RECT original{};
int corner=0;
void refreshPreview(bool animate=false);
void syncStyle(Config c);
BYTE opacity(Config c){return BYTE((255*c.alpha+50)/100);}
void fitCover(Config& c){
 if(c.shape==4||c.shape==7){c.cover=min(c.cover,400);return;}
 float k=min({c.width/340.f,c.height/144.f,2.f});
 c.cover=min(c.cover,int(min(c.height-16-34*k,c.width-158*k)));
}
int grip(HWND h,POINT p){
 RECT r;GetWindowRect(h,&r);
 int horizontal=p.x<r.left+26?1:p.x>=r.right-26?2:0;
 int vertical=p.y<r.top+26?4:p.y>=r.bottom-26?8:0;
 return horizontal&&vertical?horizontal|vertical:0;
}
void moveCard(HWND h,POINT p){
 int dx=p.x-anchor.x,dy=p.y-anchor.y;
 int x=original.left,y=original.top,w=original.right-x,ht=original.bottom-y;
 if(!corner){x+=dx;y+=dy;}
 else{
 w=clamp(w+((corner&1)?-dx:dx),280,1200);
 ht=clamp(ht+((corner&4)?-dy:dy),110,480);
 if(corner&1)x=original.right-w;if(corner&4)y=original.bottom-ht;

 auto a=(Card*)GetWindowLongPtr(h,GWLP_USERDATA);
 if(a->c.size!=3&&(a->c.shape==4||a->c.shape==7))a->c.cover=400;
 a->c.width=w;a->c.height=ht;a->c.size=3;
 }
 if(corner)paintPopup(h,*(Card*)GetWindowLongPtr(h,GWLP_USERDATA),w,ht);
 SetWindowPos(h,nullptr,x,y,0,0,SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOZORDER);
}
void commitPlacement(HWND h){
 RECT r;GetWindowRect(h,&r);
 auto v=displays();if(v.empty())return;
 int best=0;long area=-1;
 for(int i=0;i<int(v.size());i++){RECT section{};
 IntersectRect(&section,&r,&v[i].area);
 long overlap=(section.right-section.left)*(section.bottom-section.top);
 if(overlap>area){area=overlap;best=i;}}
 Config& c=styleWindow?editing:draft;
 c.pos=4;c.x=max(0L,r.left-v[best].area.left);c.y=max(0L,r.top-v[best].area.top);
 if(c.screen)c.screen=best+1;
 if(corner){if(c.size!=3&&(c.shape==4||c.shape==7))c.cover=400;c.size=3;c.width=r.right-r.left;c.height=r.bottom-r.top;fitCover(c);}
 if(styleWindow)syncStyle(c);
 else{
 SendDlgItemMessage(dlg,101,CB_SETCURSEL,c.screen,0);
 SendDlgItemMessage(dlg,102,CB_SETCURSEL,4,0);
 SendDlgItemMessage(dlg,104,CB_SETCURSEL,c.size,0);}
 PostMessage(styleWindow?styleWindow:dlg,WM_APP+12,0,0);
}
bool dragEvent(HWND h,UINT msg){
 if(!previewing)return false;
 POINT p;GetCursorPos(&p);
 if(msg==WM_SETCURSOR){
 int hit=grip(h,p);SetCursor(LoadCursor(nullptr,!hit?IDC_SIZEALL:hit==5||hit==10?IDC_SIZENWSE:IDC_SIZENESW));return true;}
 if(msg==WM_LBUTTONDOWN){
 KillTimer(host,6);popupAlpha(h,opacity(((Card*)GetWindowLongPtr(h,GWLP_USERDATA))->c));
 dragged=h;anchor=p;corner=grip(h,p);GetWindowRect(h,&original);SetCapture(h);return true;}
 if(dragged==h){
 if(msg==WM_MOUSEMOVE){moveCard(h,p);return true;}
 if(msg==WM_LBUTTONUP){moveCard(h,p);dragged=nullptr;ReleaseCapture();commitPlacement(h);return true;}
 if(msg==WM_CAPTURECHANGED){dragged=nullptr;PostMessage(styleWindow?styleWindow:dlg,WM_APP+12,0,0);}
 }
 return false;
}
