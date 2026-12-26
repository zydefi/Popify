const vector<int> groups[]={{400,101,401,102,404,409,117,410,119,120,412,114,123,520,521,522},{432,126,405,103,406,118,104,408,115,137,124,106,109,122,430,170,431,171,172,177,178,179,524},{507,402,403,105,116,125,501,502,503,504,505,506,511,512,513,514,515,523},{414,110,415,111,416,112,417,113,418,160,419,161,420,162,421,107,422,423},{},{434,180,181,182,183,435,185,108,121}};
#include <uxtheme.h>
#pragma comment(lib,"uxtheme.lib")
int page=0;
LRESULT CALLBACK themeScroll(HWND list,UINT msg,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
 // A combo list normally selects and auto-scrolls on pointer motion.
 if(msg==WM_MOUSEMOVE)return 0;
 if(msg==WM_MOUSEWHEEL){
 int delta=int(INT_PTR(GetProp(list,L"Wheel")))+GET_WHEEL_DELTA_WPARAM(w);
 SetProp(list,L"Wheel",HANDLE(INT_PTR(delta%WHEEL_DELTA)));
 int rows=delta/WHEEL_DELTA;
 if(rows){
 int top=int(SendMessage(list,LB_GETTOPINDEX,0,0));
 int count=int(SendMessage(list,LB_GETCOUNT,0,0));
 RECT box{};GetClientRect(list,&box);
 int row=max(1,int(SendMessage(list,LB_GETITEMHEIGHT,0,0)));
 int limit=max(0,count-max(1,int(box.bottom)/row));
 SendMessage(list,LB_SETTOPINDEX,clamp(top-rows*3,0,limit),0);}
 return 0;}
 if(msg==WM_NCDESTROY)RemoveProp(list,L"Wheel");
 return DefSubclassProc(list,msg,w,l);
}
LRESULT CALLBACK themeCombo(HWND combo,UINT msg,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR list){
 if((msg==WM_MOUSEWHEEL||msg==WM_MOUSEMOVE)&&SendMessage(combo,CB_GETDROPPEDSTATE,0,0)){
 if(msg==WM_MOUSEMOVE)return 0;
 return SendMessage((HWND)list,msg,w,l);}
 return DefSubclassProc(combo,msg,w,l);
}
void setupThemeList(HWND h){
 HWND combo=GetDlgItem(h,103);
 COMBOBOXINFO info{};info.cbSize=sizeof info;
 if(GetComboBoxInfo(combo,&info)&&info.hwndList){
 SetWindowSubclass(info.hwndList,themeScroll,83,0);
 SetWindowSubclass(combo,themeCombo,84,(DWORD_PTR)info.hwndList);}
}
void colorControls(HWND h){
 surfaces(h,draft.dark!=0,true);
 for(int id:{507,108,116,125,124,106,109,181,501,502,503,504,505,506})SetWindowTheme(GetDlgItem(h,id),draft.dark?L"":nullptr,draft.dark?L"":nullptr);
}
void selectPage(HWND h,int n){
 if(n==4)n=1;
 bool visible=IsWindowVisible(h)!=FALSE;
 if(visible)SendMessage(h,WM_SETREDRAW,FALSE,0);
 page=n;
 if(INT_PTR(GetProp(h,L"SurfaceMode"))!=draft.dark+1){
 colorControls(h);SetProp(h,L"SurfaceMode",HANDLE(INT_PTR(draft.dark+1)));}
 const wchar_t* headings[]={finnish::position,finnish::appearance,finnish::notifications,finnish::shortcuts,finnish::savedThemes,finnish::application};
 wchar_t title[100]{};GetDlgItemText(h,150+n,title,100);SetDlgItemText(h,132,draft.english?title:headings[n]);
 for(int i=0;i<6;i++)for(auto id:groups[i]){
 HWND item=GetDlgItem(h,id);
 if(bool(GetWindowLong(item,GWL_STYLE)&WS_VISIBLE)!=(i==n))
 SetWindowPos(item,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOREDRAW|(i==n?SWP_SHOWWINDOW:SWP_HIDEWINDOW));}
 if(visible)SendMessage(h,WM_SETREDRAW,TRUE,0);
 RedrawWindow(h,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN|(visible?RDW_UPDATENOW:0));
 if(n==5)PostMessage(h,WM_TIMER,74,0);
}
INT_PTR panel(HWND h,UINT msg,WPARAM w,LPARAM l){
 static HBRUSH light=CreateSolidBrush(RGB(241,245,244)),night=CreateSolidBrush(RGB(19,24,30)),darkPaper=CreateSolidBrush(RGB(32,40,49));
 bool dark=draft.dark!=0;HBRUSH bg=dark?night:light;HBRUSH sheet=dark?darkPaper:(HBRUSH)GetStockObject(WHITE_BRUSH);
 static HFONT title{},section{};
 if(msg==WM_INITDIALOG){
 auto font=[&](int size){return CreateFont(-MulDiv(size,GetDpiForWindow(h),96),0,0,0,700,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"Segoe UI");};
 if(!title){title=font(31);section=font(20);}
 for(int id:{130,132})SendDlgItemMessage(h,id,WM_SETFONT,(WPARAM)(id==130?title:section),FALSE);}
 if(dark&&(msg==WM_CTLCOLOREDIT||msg==WM_CTLCOLORLISTBOX))return fieldColor(w);
 if(msg==WM_CTLCOLORDLG)return (INT_PTR)bg;
 if(msg==WM_CTLCOLORSTATIC||msg==WM_CTLCOLORBTN){
 int id=GetDlgCtrlID((HWND)l);HDC dc=(HDC)w;
 SetTextColor(dc,dark?RGB(232,239,242):id==131||id==404||id==413||id==423?RGB(73,98,90):RGB(18,45,38));
 bool outer=id==130||id==131;
 SetBkColor(dc,dark?(outer?RGB(19,24,30):RGB(32,40,49)):outer?RGB(241,245,244):RGB(255,255,255));
 return (INT_PTR)(outer?bg:sheet);}
 if(msg==WM_ERASEBKGND){
 HDC dc=(HDC)w;RECT r;GetClientRect(h,&r);FillRect(dc,&r,bg);
 g::Graphics b(dc);b.SetSmoothingMode(g::SmoothingModeAntiAlias);g::SolidBrush paper(dark?0xff202831:0xffffffff);
 RECT box{133,99,443,311};MapDialogRect(h,&box);roundBox(b,paper,float(box.left),float(box.top),float(box.right-box.left),float(box.bottom-box.top),17);
 return TRUE;}
 if(msg==WM_MEASUREITEM&&w==103){
 ((MEASUREITEMSTRUCT*)l)->itemHeight=MulDiv(58,GetDpiForWindow(h),96);return TRUE;}
 if(msg==WM_DRAWITEM){
 auto d=(DRAWITEMSTRUCT*)l;
 if(w==185){
 RECT r=d->rcItem;FillRect(d->hDC,&r,sheet);
 g::Graphics b(d->hDC);b.SetSmoothingMode(g::SmoothingModeAntiAlias);
 g::SolidBrush tile(dark?0xff172027:0xffeff5f3);
 roundBox(b,tile,0,0,float(r.right),float(r.bottom),9);
 bool en=draft.english;
 float u=GetDpiForWindow(h)/96.f,row=r.bottom/3.f;
 auto line=[&](int i,PCWSTR name,const wstring& value,bool ok){
 float y=(i+.5f)*row;
 g::SolidBrush dot(ok?(dark?0xff76efbc:0xff13734e):(dark?0xffffbf70:0xff995300));
 b.FillEllipse(&dot,10*u,y-3*u,6*u,6*u);
 label(b,name,24*u,y-9*u,r.right*.42f,13*u,dark?0xffbdd0da:0xff405b54,false);
 label(b,value,r.right*.47f,y-9*u,r.right*.51f,13*u,dark?0xffeff6fa:0xff142e27,true);
 };
 auto reason=[&](int issue){auto& m=statusMessages[issue>=0&&issue<IssueCount?issue:Checking];return en?m.title:m.fi;};
 line(0,L"Spotify",last.title.empty()?reason(last.issue):last.playing?(en?L"Playing":finnish::playing):(en?L"Paused":finnish::paused),!last.title.empty());
 bool audible=statusLevel>=0&&statusIssue!=Muted;
 line(1,en?L"Volume mixer":finnish::volumeMixer,audible?to_wstring(statusLevel)+L" %":reason(statusIssue),audible);
 line(2,en?L"Hotkeys":finnish::hotkeys,!keyError?(en?L"Active":finnish::active):keyError==ERROR_HOTKEY_ALREADY_REGISTERED?(en?L"Shortcut already in use":finnish::shortcutAlreadyInUse):(en?L"Registration failed":finnish::registrationFailed),!keyError);
 return TRUE;}
 if(w==404){
 RECT r=d->rcItem;FillRect(d->hDC,&r,sheet);
 g::Graphics b(d->hDC);b.SetSmoothingMode(g::SmoothingModeAntiAlias);
 g::SolidBrush tile(dark?0xff213e38:0xffe2f6ec);
 roundBox(b,tile,0,0,float(r.right),float(r.bottom),8);
 float u=GetDpiForWindow(h)/96.f;
 DWORD ink=dark?0xff87ebc4:0xff126448;
 label(b,L"↔",10*u,(r.bottom-29*u)/2,32*u,22*u,ink,true);
 label(b,draft.english?L"Drag the popup to position it":finnish::dragThePopupToPositionIt,42*u,r.bottom*.5f-20*u,r.right-48*u,15*u,ink,true);
 label(b,draft.english?L"Drag a corner to resize it.":finnish::dragACornerToResizeIt,42*u,r.bottom*.5f,r.right-48*u,13*u,dark?0xffe0f6ed:0xff284f40,false);
 return TRUE;}
 if(w>=520&&w<=524){
 RECT r=d->rcItem;FillRect(d->hDC,&r,sheet);
 g::Graphics alert(d->hDC);alert.SetSmoothingMode(g::SmoothingModeAntiAlias);
 DWORD tone=dark?0xffe78387:0xffb94651;float u=min(r.right,r.bottom)*.56f;
 g::Pen red(tone,max(1.f,u*.07f));
 alert.DrawEllipse(&red,(r.right-u)/2,(r.bottom-u)/2,u,u);
 label(alert,L"!",0,(r.bottom-u)/2-u*.04f,float(r.right),u*.72f,tone,true,g::StringAlignmentCenter);return TRUE;}
 if(w==140){
 Card sample{currentTrack(draft),draft,true,previewVolume};
 if(longSince)sample.born=longSince;
 drawCard(d->hDC,d->rcItem,sample,true);return TRUE;}
 RECT r=d->rcItem;
 if(w==103){
 if(d->itemID>=size(themes))return TRUE;
 Config c=draft;c.theme=themeId(d->itemID);c.size=3;c.width=404;c.height=144;c.cover=78;
 c.progress=1;c.artist=1;c.art=1;c.shape=0;
 bool selected=(d->itemState&ODS_SELECTED)!=0;
 bool custom=c.theme==4;
 float height=float(r.bottom-r.top),width=float(r.right-r.left);
 float unit=GetDpiForWindow(h)/96.f;
 bool compact=height<45*unit;
 g::Bitmap bitmap(r.right-r.left,r.bottom-r.top);
 {g::Graphics b(&bitmap);b.Clear(dark?(selected?0xff205845:custom?0xff263c50:0xff313f4c):selected?0xffd5f3e7:custom?0xffeef6ff:0xffffffff);
 b.SetSmoothingMode(g::SmoothingModeAntiAlias);
 b.SetTextRenderingHint(g::TextRenderingHintAntiAliasGridFit);
 float scale=(height-(compact?6:10)*unit)/144.f;
 auto saved=b.Save();
 b.TranslateTransform(8*unit,(height-144*scale)/2);
 b.ScaleTransform(scale,scale);
 render(b,{currentTrack(c),c,true,previewVolume});
 b.Restore(saved);
 float left=404*scale+19*unit;
 label(b,themes[c.theme].name,left,(height-21*unit)/2,width-left-6*unit,15*unit,dark?(custom?0xff78f4c7:0xffeff6fa):custom?0xff00684b:0xff152822,true);
 if(selected){g::SolidBrush accent(0xff13734e);roundBox(b,accent,0,4*unit,3*unit,height-8*unit,1.5f*unit);}
 }
 g::Graphics target(d->hDC);target.DrawImage(&bitmap,int(r.left),int(r.top));
 return TRUE;}
 bool nav=w>=150&&w<156,active=nav&&int(w)==150+page;
 bool inside=w==121||(w>=177&&w<=183)||w==126||w==120||w==122||w==123;
 FillRect(d->hDC,&r,inside?sheet:bg);g::Graphics b(d->hDC);
 b.SetSmoothingMode(g::SmoothingModeAntiAlias);b.SetTextRenderingHint(g::TextRenderingHintAntiAliasGridFit);
 bool primary=w==122||w==126||w==IDOK||active;
 g::SolidBrush fill(primary?0xff106749:dark?(nav?0xff13181e:0xff354554):inside?0xffd9f6e8:nav?0xfff1f5f4:0xffffffff);
 float font=14.f*GetDpiForWindow(h)/96;
 roundBox(b,fill,0,0,float(r.right),float(r.bottom),9);
 wchar_t s[64];GetWindowText(d->hwndItem,s,64);
 if(w==126){
 constexpr DWORD tones[]={0xffff696e,0xffffb455,0xffffe578,0xff6af6ae,0xff72dbff,0xffb7a4ff,0xffff96e3};
 float radius=font*.72f;
 for(int i=0;i<7;i++){g::SolidBrush slice(tones[i]);b.FillPie(&slice,font*.78f,r.bottom/2.f-radius,2*radius,2*radius,360.f*i/7,52.f);}
 g::SolidBrush core(0xff106749);b.FillEllipse(&core,1.17f*font,r.bottom/2.f-.33f*font,.66f*font,.66f*font);}
 label(b,s,nav?12.f:w==126?font*1.35f:0,(r.bottom-font*1.35f)/2+(d->itemState&ODS_SELECTED?1:0),float(r.right)-(nav?14.f:w==126?font*1.35f:0),font,primary||dark?0xffffffff:0xff154037,true,nav?g::StringAlignmentNear:g::StringAlignmentCenter);
 if(d->itemState&ODS_FOCUS){InflateRect(&r,-4,-4);DrawFocusRect(d->hDC,&r);}
 return TRUE;}
 return FALSE;
}
