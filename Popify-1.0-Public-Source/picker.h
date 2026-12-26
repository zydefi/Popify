struct Picker{
 int index,color;
 float hue=0,sat=0,value=1;
 bool updating=false;
 void decode(int c){
 color=c;int r=c>>16,g=(c>>8)&255,b=c&255,hi=max({r,g,b}),delta=hi-min({r,g,b});
 value=hi/255.f;sat=hi?float(delta)/hi:0;
 if(delta){hue=hi==r?float(g-b)/delta:hi==g?2+float(b-r)/delta:4+float(r-g)/delta;if(hue<0)hue+=6;}
 }
 int rgb(float v)const{
 auto component=[&](float n){float k=fmodf(n+hue,6);return int(round(255*v*(1-sat*clamp(min(k,4-k),0.f,1.f))));};
 return component(5)*65536+component(3)*256+component(1);
 }
 void refresh(HWND h,bool fields,bool apply=true){
 if(fields){updating=true;for(int i=0;i<3;i++)SetDlgItemInt(h,304+i,(color>>(16-i*8))&255,FALSE);updating=false;}
 for(int id:{301,302,303})InvalidateRect(GetDlgItem(h,id),nullptr,FALSE);
 if(!apply)return;
 if(index==6){editing.outline=color;if(!editing.pattern||editing.pattern==noBorder)editing.pattern=1;if(!editing.stroke100)editing.stroke100=defaultStroke;}
 else{
 if(editing.theme!=4)for(int i=0;i<6;i++)editing.rgb[i]=paletteColor(editing,i);
 editing.theme=4;editing.rgb[index]=color;}

 SendDlgItemMessage(styleWindow,245,CB_SETCURSEL,editing.pattern,0);
 InvalidateRect(GetDlgItem(styleWindow,240),nullptr,FALSE);
 InvalidateRect(GetDlgItem(styleWindow,250+index),nullptr,FALSE);
 for(auto win:cards)if(auto a=(Card*)GetWindowLongPtr(win,GWLP_USERDATA)){a->c=editing;redrawPopup(win);}
 }
 void draw(DRAWITEMSTRUCT* d){
 int w=d->rcItem.right,h=d->rcItem.bottom;if(!w||!h)return;
 float x=float(w-1),y=float(h-1);g::Graphics b(d->hDC);
 if(d->CtlID==303){b.Clear(0xff000000u|color);return;}
 g::Pen edge(0xff101010,4),ring(0xffffffff,2);
 if(d->CtlID==301){
 g::Color stops[]={0xffff0000,0xffffff00,0xff00ff00,0xff00ffff,0xff0000ff,0xffff00ff,0xffff0000};
 float pos[]={0,1/6.f,2/6.f,.5f,4/6.f,5/6.f,1};
 g::LinearGradientBrush spectrum(g::Point(0,0),g::Point(w,0),stops[0],stops[6]);spectrum.SetInterpolationColors(stops,pos,7);
 b.FillRectangle(&spectrum,0,0,w,h);
 g::LinearGradientBrush fade(g::Point(0,0),g::Point(0,h),0x00ffffff,0xffffffff);b.FillRectangle(&fade,0,0,w,h);
 b.SetSmoothingMode(g::SmoothingModeAntiAlias);
 for(auto pen:{&edge,&ring})b.DrawEllipse(pen,x*hue/6-6,y*(1-sat)-6,12.f,12.f);
 }else{
 g::LinearGradientBrush brightness(g::Point(0,0),g::Point(0,h),0xff000000u|rgb(1),0xff000000);
 b.FillRectangle(&brightness,0,0,w,h);
 for(auto pen:{&edge,&ring})b.DrawLine(pen,0.f,y*(1-value),x,y*(1-value));}
 }
};
LRESULT CALLBACK mapProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR data){
 if(m==WM_SETCURSOR){SetCursor(LoadCursor(nullptr,IDC_CROSS));return TRUE;}
 if(m==WM_LBUTTONDOWN)SetCapture(h);
 if(m==WM_LBUTTONDOWN||((m==WM_MOUSEMOVE||m==WM_LBUTTONUP)&&GetCapture()==h)){
 auto p=(Picker*)data;RECT r;GetClientRect(h,&r);
 float x=clamp(GET_X_LPARAM(l)/float(max(1L,r.right-1)),0.f,1.f);
 float y=clamp(GET_Y_LPARAM(l)/float(max(1L,r.bottom-1)),0.f,1.f);
 if(GetDlgCtrlID(h)==301){p->hue=x*6;p->sat=1-y;if(!p->value)p->value=1;}else p->value=1-y;
 p->color=p->rgb(p->value);p->refresh(GetParent(h),true);
 if(m==WM_LBUTTONUP)ReleaseCapture();return 0;}
 return DefSubclassProc(h,m,w,l);
}
void placePicker(HWND h){
 RECT model,r,parent;GetWindowRect(GetDlgItem(styleWindow,240),&model);GetWindowRect(h,&r);GetWindowRect(styleWindow,&parent);
 MONITORINFO mi{};mi.cbSize=sizeof mi;GetMonitorInfo(MonitorFromWindow(styleWindow,MONITOR_DEFAULTTONEAREST),&mi);
 RECT a=mi.rcWork;LONG W=r.right-r.left,H=r.bottom-r.top;
 LONG x=(model.left+model.right-W)/2,y=model.bottom+8;
 if(y+H>a.bottom){
 LONG shift=min(y+H-a.bottom,max(0L,parent.top-a.top));
 if(shift)SetWindowPos(styleWindow,nullptr,parent.left,parent.top-shift,0,0,SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOZORDER);
 y-=shift;
 if(y+H>a.bottom){
 if(model.right+W+8<=a.right)x=model.right+8;
 else if(model.left-W-8>=a.left)x=model.left-W-8;
 else if(model.top-shift-H-8>=a.top)y=model.top-shift-H-8;
 }}
 SetWindowPos(h,nullptr,clamp(x,a.left,max(a.left,a.right-W)),clamp(y,a.top,max(a.top,a.bottom-H)),0,0,SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOZORDER);
}
INT_PTR CALLBACK pickerDialog(HWND h,UINT m,WPARAM w,LPARAM l){
 auto p=(Picker*)GetWindowLongPtr(h,DWLP_USER);
 if(m==WM_INITDIALOG){
 p=(Picker*)l;SetWindowLongPtr(h,DWLP_USER,l);setIcons(h);surfaces(h,editing.dark!=0);
 if(!editing.english)finnish::apply(h,finnish::picker);
 for(int i:{301,302})SetWindowSubclass(GetDlgItem(h,i),mapProc,1,l);
 for(int i:{304,305,306})SendDlgItemMessage(h,i,EM_SETLIMITTEXT,3,0);
 placePicker(h);p->refresh(h,true,false);return TRUE;}
 if(!p)return FALSE;
 if(m==WM_CTLCOLORDLG||m==WM_CTLCOLORSTATIC){
 static HBRUSH pale=CreateSolidBrush(RGB(241,245,244)),dark=CreateSolidBrush(RGB(19,24,30));
 SetBkMode((HDC)w,TRANSPARENT);SetTextColor((HDC)w,editing.dark?RGB(235,240,245):RGB(23,46,43));
 return (INT_PTR)(editing.dark?dark:pale);}
 if(editing.dark&&m==WM_CTLCOLOREDIT)return fieldColor(w);
 if(m==WM_DRAWITEM){auto d=(DRAWITEMSTRUCT*)l;if(w>=301&&w<=303)p->draw(d);else editorButton(d,editing.dark!=0);return TRUE;}
 if(m==WM_CLOSE){EndDialog(h,IDCANCEL);return TRUE;}
 if(m==WM_COMMAND&&!p->updating){
 int id=LOWORD(w);
 if(id==IDCANCEL){EndDialog(h,id);return TRUE;}
 if(id==IDOK||(HIWORD(w)==EN_CHANGE&&id>=304&&id<=306)){
 int c=0;
 for(int i:{304,305,306}){BOOL ok;UINT v=GetDlgItemInt(h,i,&ok,FALSE);
 if(!ok||v>255){if(id==IDOK){MessageBeep(MB_ICONWARNING);SetFocus(GetDlgItem(h,i));SendDlgItemMessage(h,i,EM_SETSEL,0,-1);}return TRUE;}c=c*256+v;}
 p->decode(c);p->refresh(h,false);if(id==IDOK)EndDialog(h,IDOK);return TRUE;}}
 return FALSE;
}
void pickColor(HWND h,int index){
 Config before=editing;RECT prevRect;GetWindowRect(h,&prevRect);
 Picker p{index,0};p.decode(paletteColor(editing,index));
 if(DialogBoxParam(app,MAKEINTRESOURCE(300),h,pickerDialog,(LPARAM)&p)!=IDOK)editing=before;
 SetWindowPos(h,nullptr,prevRect.left,prevRect.top,0,0,SWP_NOSIZE|SWP_NOACTIVATE|SWP_NOZORDER);
 filling=true;
 SendDlgItemMessage(h,245,CB_SETCURSEL,editing.pattern,0);setNumber(h,246,editing.stroke100,100,editing.english!=0);filling=false;
 SendMessage(h,WM_APP+12,0,0);
}
