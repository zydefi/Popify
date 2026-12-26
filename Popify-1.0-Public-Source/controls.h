#include <dwmapi.h>
#pragma comment(lib,"dwmapi.lib")
wstring keyNameEnglish(int k){
 int v=k&255;
 if(!v)return L"—";
 if((v>='A'&&v<='Z')||(v>='0'&&v<='9'))return wstring(1,wchar_t(v));
 if(v>=VK_F1&&v<=VK_F24)return L"F"+to_wstring(v-VK_F1+1);
 if(v>=VK_NUMPAD0&&v<=VK_NUMPAD9)return L"Numpad "+to_wstring(v-VK_NUMPAD0);
 switch(v){
 case VK_RETURN:return (k&0x800)?L"Numpad Enter":L"Enter";
 case VK_LEFT:return L"Left Arrow";
 case VK_RIGHT:return L"Right Arrow";
 case VK_UP:return L"Up Arrow";
 case VK_DOWN:return L"Down Arrow";
 case VK_SPACE:return L"Space";
 case VK_ESCAPE:return L"Esc";
 case VK_TAB:return L"Tab";
 case VK_BACK:return L"Backspace";
 case VK_DELETE:return L"Delete";
 case VK_INSERT:return L"Insert";
 case VK_PRIOR:return L"Page Up";
 case VK_NEXT:return L"Page Down";
 case VK_HOME:return L"Home";
 case VK_END:return L"End";
 case VK_PAUSE:return L"Pause";
 case VK_CAPITAL:return L"Caps Lock";
 case VK_NUMLOCK:return L"Num Lock";
 case VK_SCROLL:return L"Scroll Lock";
 case VK_SNAPSHOT:return L"Print Screen";
 case VK_APPS:return L"Menu";
 case VK_MULTIPLY:return L"Numpad *";
 case VK_ADD:return L"Numpad +";
 case VK_SUBTRACT:return L"Numpad -";
 case VK_DIVIDE:return L"Numpad /";
 case VK_DECIMAL:return L"Numpad Decimal";
 case VK_MEDIA_NEXT_TRACK:return L"Next Track";
 case VK_MEDIA_PREV_TRACK:return L"Previous Track";
 case VK_MEDIA_PLAY_PAUSE:return L"Play / Pause";
 case VK_MEDIA_STOP:return L"Stop";
 case VK_VOLUME_UP:return L"Volume Up";
 case VK_VOLUME_DOWN:return L"Volume Down";
 case VK_VOLUME_MUTE:return L"Mute";
 }
 wchar_t symbol=wchar_t(MapVirtualKey(v,MAPVK_VK_TO_CHAR));
 return symbol>=32?wstring(1,symbol):L"Key "+to_wstring(v);
}
HBRUSH fieldBrush(){
 static HBRUSH b=CreateSolidBrush(RGB(49,63,76));return b;
}
LRESULT CALLBACK surfaceProc(HWND h,UINT m,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR mode){
 if(m==WM_ERASEBKGND)return 1;
 if(m!=WM_PAINT&&m!=WM_PRINTCLIENT){
 auto ret=DefSubclassProc(h,m,w,l);
 if(m==WM_SETFOCUS||m==WM_KILLFOCUS||m==CB_SETCURSEL||m==HKM_SETHOTKEY||m==WM_KEYUP||m==WM_KEYDOWN||m==BM_SETCHECK||m==WM_ENABLE||m==TBM_SETPOS)InvalidateRect(h,nullptr,FALSE);
 return ret;}
 PAINTSTRUCT ps{};HDC dc=m==WM_PAINT?BeginPaint(h,&ps):(HDC)w;
 RECT r;GetClientRect(h,&r);int id=GetDlgCtrlID(h);
 int W=r.right,H=r.bottom;float u=GetDpiForWindow(h)/96.f;
 bool focus=h==GetFocus();
 if(mode==1){
 RECT thumb;SendMessage(h,TBM_GETTHUMBRECT,0,(LPARAM)&thumb);
 float x=(thumb.left+thumb.right)/2.f,y=(thumb.top+thumb.bottom)/2.f;
 g::Graphics b(dc);b.Clear(id==247?0xff13181e:0xff202831);b.SetSmoothingMode(g::SmoothingModeAntiAlias);
 g::SolidBrush back(0xff526372),accent(0xff58dbac);
 roundBox(b,back,5*u,y-2*u,W-10*u,4*u,2*u);
 if(x>6*u)roundBox(b,accent,5*u,y-2*u,x-5*u,4*u,min(2*u,(x-5*u)/2));
 b.FillEllipse(&accent,x-7*u,y-7*u,14*u,14*u);}
 else{
 bool check=mode==4||mode==5;
 if(check){SetDCBrushColor(dc,mode==4?RGB(32,40,49):RGB(19,24,30));FillRect(dc,&r,(HBRUSH)GetStockObject(DC_BRUSH));}
 else FillRect(dc,&r,mode==6?(HBRUSH)GetStockObject(WHITE_BRUSH):fieldBrush());
 auto old=SelectObject(dc,(HFONT)SendMessage(h,WM_GETFONT,0,0));
 SetBkMode(dc,TRANSPARENT);SetTextColor(dc,mode==6?RGB(18,45,38):RGB(239,246,250));
 wchar_t text[512]{};GetWindowText(h,text,512);
 RECT tx=r;tx.left=int(6*u);
 if(mode==2){
 tx.right-=int(20*u);
 if(id==103){
 DRAWITEMSTRUCT d{ODT_COMBOBOX,103,UINT(SendMessage(h,CB_GETCURSEL,0,0)),ODA_DRAWENTIRE,ODS_COMBOBOXEDIT,h,dc,{0,0,tx.right,H},0};
 SendMessage(GetParent(h),WM_DRAWITEM,103,(LPARAM)&d);text[0]=0;}
 {g::Graphics b(dc);b.SetSmoothingMode(g::SmoothingModeAntiAlias);g::Pen p(0xffd8e6e9,1.5f*u);
 float x=W-10*u,y=H*.5f;b.DrawLine(&p,x-4*u,y-2*u,x,y+2*u);b.DrawLine(&p,x,y+2*u,x+4*u,y-2*u);}}
 if(mode==3||mode==6){
 int k=int(SendMessage(h,HKM_GETHOTKEY,0,0));wstring key;
 if(k&0x200)key+=L"Ctrl + ";if(k&0x100)key+=L"Shift + ";if(k&0x400)key+=L"Alt + ";
 key+=keyNameEnglish(k);wcscpy_s(text,key.c_str());}
 if(check){
 bool on=SendMessage(h,BM_GETCHECK,0,0)==BST_CHECKED;
 g::Graphics b(dc);b.SetSmoothingMode(g::SmoothingModeAntiAlias);
 g::SolidBrush tile(on?0xff5bdbad:0xff546575);float y=H*.5f;
 roundBox(b,tile,u,y-7*u,14*u,14*u,3*u);tx.left=int(21*u);
 if(on){g::Pen p(0xff112921,2*u);b.DrawLine(&p,4*u,y,7*u,y+3*u);b.DrawLine(&p,7*u,y+3*u,12*u,y-3*u);}}
 DrawText(dc,text,-1,&tx,DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS|DT_NOPREFIX);SelectObject(dc,old);}
 if(focus){SetDCBrushColor(dc,RGB(92,214,177));FrameRect(dc,&r,(HBRUSH)GetStockObject(DC_BRUSH));}
 if(m==WM_PAINT)EndPaint(h,&ps);return 0;
}
void surfaces(HWND h,bool dark,bool mainPage=false){
 BOOL enabled=dark;DwmSetWindowAttribute(h,20,&enabled,sizeof enabled);
 for(HWND item=GetWindow(h,GW_CHILD);item;item=GetWindow(item,GW_HWNDNEXT)){
 wchar_t cls[64]{};GetClassName(item,cls,64);
 int mode=!lstrcmpi(cls,TRACKBAR_CLASS)?1:!lstrcmpi(cls,L"ComboBox")?2:!lstrcmpi(cls,HOTKEY_CLASS)?3:
 !lstrcmpi(cls,L"Button")&&(GetWindowLong(item,GWL_STYLE)&BS_TYPEMASK)==BS_AUTOCHECKBOX?(mainPage?4:5):0;
 if(mode==2){COMBOBOXINFO info{};info.cbSize=sizeof info;if(GetComboBoxInfo(item,&info))SetWindowTheme(info.hwndList,dark?L"DarkMode_Explorer":nullptr,nullptr);}
 if(!lstrcmpi(cls,L"Edit"))SetWindowTheme(item,dark?L"DarkMode_Explorer":nullptr,nullptr);
 if(mode){
 if(dark||mode==3)SetWindowSubclass(item,surfaceProc,71,dark?mode:6);else RemoveWindowSubclass(item,surfaceProc,71);
 InvalidateRect(item,nullptr,TRUE);}}
}
INT_PTR fieldColor(WPARAM w){
 SetBkColor((HDC)w,RGB(49,63,76));SetTextColor((HDC)w,RGB(239,246,250));return (INT_PTR)fieldBrush();
}
void editorButton(DRAWITEMSTRUCT* d,bool dark){
 RECT r=d->rcItem;g::Graphics b(d->hDC);b.Clear(dark?0xff13181e:0xfff1f5f4);
 b.SetSmoothingMode(g::SmoothingModeAntiAlias);
 bool primary=d->CtlID==IDOK;g::SolidBrush fill(primary?0xff106749:dark?0xff354554:0xffffffff);
 roundBox(b,fill,0,0,float(r.right),float(r.bottom),7);
 wchar_t s[128];GetWindowText(d->hwndItem,s,128);float f=14*GetDpiForWindow(d->hwndItem)/96.f;
 label(b,s,0,(r.bottom-f*1.35f)/2+(d->itemState&ODS_SELECTED?1:0),float(r.right),f,primary||dark?0xffffffff:0xff154037,true,g::StringAlignmentCenter);
 if(d->itemState&ODS_FOCUS){InflateRect(&r,-4,-4);DrawFocusRect(d->hDC,&r);}
}
