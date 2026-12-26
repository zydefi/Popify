#include "editor.h"
int oldSize;
bool filling;
bool readStyle(HWND h,Config& c){
 c=editing;
 c.size=IsDlgButtonChecked(h,201)?3:oldSize;

 c.pattern=max(0,(int)SendDlgItemMessage(h,245,CB_GETCURSEL,0,0));
 bool good=true;
 auto read=[&](int id,int lo,int hi){
 BOOL ok;int n=GetDlgItemInt(h,id,&ok,FALSE);
 if(!ok||n<lo||n>hi)good=false;
 return clamp(n,lo,hi);};
 c.width=read(202,280,1200);c.height=read(203,110,480);c.cover=read(204,0,400);if(c.pattern!=noBorder){
 int width=readNumber(h,246,100);
 if(width<0||width>800)good=false;
 else if(width==0)c.pattern=noBorder;
 else c.stroke100=width;
 }
 return good;
}
void syncStyle(Config c){
 filling=true;
 CheckDlgButton(styleWindow,201,c.size==3);
 SetDlgItemInt(styleWindow,202,c.width,FALSE);SetDlgItemInt(styleWindow,203,c.height,FALSE);SetDlgItemInt(styleWindow,204,c.cover,FALSE);
 filling=false;
}
int paletteColor(Config c,int i){
 if(i==6)return c.pattern==0?int(themeEdge(c)&0xffffff):c.outline;
 if(c.theme==4)return c.rgb[i];
 auto t=themes[c.theme];DWORD v[]={t.start,t.end,t.accent,t.light?0x15241fu:0xf9fbfcu,t.light?0x40505au:0xc1cbd0u,t.accent};
 return v[i];
}
#include "controls.h"
#include "picker.h"
INT_PTR CALLBACK styleDialog(HWND h,UINT msg,WPARAM w,LPARAM l){
 static HBRUSH pale=CreateSolidBrush(RGB(241,245,244)),dark=CreateSolidBrush(RGB(19,24,30));
 if(editing.dark&&(msg==WM_CTLCOLOREDIT||msg==WM_CTLCOLORLISTBOX))return fieldColor(w);
 if(msg==WM_CTLCOLORDLG)return (INT_PTR)(editing.dark?dark:pale);
 if(msg==WM_CTLCOLORSTATIC||msg==WM_CTLCOLORBTN){
 SetBkMode((HDC)w,TRANSPARENT);SetTextColor((HDC)w,editing.dark?RGB(235,240,245):RGB(23,46,43));
 return (INT_PTR)(editing.dark?dark:pale);}
 if(msg==WM_INITDIALOG){
 setIcons(h);surfaces(h,editing.dark!=0);styleWindow=h;filling=true;selectedPart=editing.progress?5:2;
 if(!editing.english){
 SetWindowText(h,finnish::editorTitle);
 finnish::apply(h,finnish::editor);}
 if(editing.dark)SetWindowTheme(GetDlgItem(h,201),L"",L"");
 PCWSTR names[]={finnish::cover,finnish::playbackStatus,finnish::title,finnish::artist,finnish::volume,finnish::progress,finnish::elapsed,finnish::remaining,finnish::themeColor,finnish::solid,finnish::dashed,finnish::dotted,finnish::none};
 PCWSTR en[]={L"Cover",L"Playback status",L"Title",L"Artist",L"Volume",L"Progress",L"Elapsed time",L"Remaining time",L"Theme color",L"Solid",L"Dashed",L"Dotted",L"None"};
 for(int i=0;i<13;i++)SendDlgItemMessage(h,i<8?241:245,CB_ADDSTRING,0,(LPARAM)(editing.english?en[i]:names[i]));
 SendDlgItemMessage(h,241,CB_SETCURSEL,selectedPart,0);updatePercent(h);
 SendDlgItemMessage(h,245,CB_SETCURSEL,editing.pattern,0);
 setNumber(h,246,editing.stroke100,100,editing.english!=0);
 EnableWindow(GetDlgItem(h,246),editing.pattern!=noBorder);EnableWindow(GetDlgItem(h,256),editing.pattern!=noBorder);
 SetWindowSubclass(GetDlgItem(h,240),modelProc,1,0);syncStyle(editing);
 return TRUE;}
 if(msg==WM_APP+12){
 Config c;if(readStyle(h,c)){editing=c;previewCard(c);}
 for(int id=250;id<=256;id++)InvalidateRect(GetDlgItem(h,id),nullptr,FALSE);
 InvalidateRect(GetDlgItem(h,240),nullptr,FALSE);return TRUE;}
 if(msg==WM_DRAWITEM){
 auto d=(DRAWITEMSTRUCT*)l;RECT r=d->rcItem;
 if(w==260){
 g::Graphics b(d->hDC);b.Clear(editing.dark?0xff13181e:0xfff1f5f4);
 b.SetSmoothingMode(g::SmoothingModeAntiAlias);
 g::SolidBrush tile(editing.dark?0xff213e38:0xffd5f6e8);
 roundBox(b,tile,0,0,float(r.right),float(r.bottom),9);
 float unit=GetDpiForWindow(h)/96.f;
 wchar_t hint[180]{};GetWindowText(d->hwndItem,hint,180);
 label(b,hint,0,(r.bottom-21*unit)/2,float(r.right),15*unit,editing.dark?0xff94f5cc:0xff10553c,true,g::StringAlignmentCenter);
 return TRUE;}
 if(w==242||w==243||w==206||w==207||w==IDOK||w==IDCANCEL)editorButton(d,editing.dark!=0);
 else if(w==240)drawModel(d->hDC,r.right,r.bottom);
 else if(w>=250&&w<=256){
 PCWSTR fi[]={finnish::startColor,finnish::endColor,finnish::accentColor,finnish::titleColor,finnish::artistTime,finnish::progressColor,finnish::border};
 PCWSTR en[]={L"Start",L"End",L"Accent",L"Title",L"Artist & time",L"Progress",L"Border"};
 int i=int(w)-250;g::Graphics b(d->hDC);b.SetSmoothingMode(g::SmoothingModeAntiAlias);
 b.Clear(editing.dark?0xff13181e:0xfff1f5f4);
 g::SolidBrush tile(editing.dark?0xff354554:0xffffffff),sample(0xff000000u|paletteColor(editing,i));
 float unit=GetDpiForWindow(h)/96.f;
 roundBox(b,tile,0,0,float(r.right),float(r.bottom),7);
 if(i==6&&editing.pattern==noBorder){label(b,editing.english?L"Off":finnish::off,0,(r.bottom-19*unit)/2,float(r.right),14*unit,editing.dark?0xffbac7cb:0xff607067,true,g::StringAlignmentCenter);return TRUE;}
 roundBox(b,sample,7*unit,(r.bottom-19*unit)/2,19*unit,19*unit,5);
 label(b,editing.english?en[i]:fi[i],31*unit,(r.bottom-19*unit)/2,r.right-32*unit,14*unit,editing.dark?0xfff4f8ff:0xff18392e,true);}
 return TRUE;}
 if(msg==WM_CLOSE){EndDialog(h,IDCANCEL);return TRUE;}
 if(msg!=WM_COMMAND||filling)return FALSE;
 int id=LOWORD(w);
 if(id==207){
 // Reset only appearance. Keep screen, position, timing, language and shortcuts.
 Config base;
 editing.theme=base.theme;editing.direction=base.direction;editing.shape=base.shape;
 editing.size=oldSize=base.size;editing.width=cardWidth(base);
 editing.height=cardHeight({currentTrack(base),base,true});editing.cover=base.cover;
 editing.stroke100=base.stroke100;editing.pattern=base.pattern;editing.outline=base.outline;
 editing.radius=base.radius;editing.alpha=base.alpha;
 editing.art=base.art;editing.artist=base.artist;editing.progress=base.progress;
 copy(begin(base.rgb),end(base.rgb),begin(editing.rgb));
 for(int i=0;i<8;i++){editing.dx[i]=editing.dy[i]=0;editing.partSize[i]=base.partSize[i];}
 filling=true;
 SendDlgItemMessage(h,245,CB_SETCURSEL,editing.pattern,0);
 EnableWindow(GetDlgItem(h,246),TRUE);EnableWindow(GetDlgItem(h,256),TRUE);
 setNumber(h,246,editing.stroke100,100,editing.english!=0);
 syncStyle(editing);updatePercent(h);
 SendMessage(h,WM_APP+12,0,0);return TRUE;
 }
 if(id==245&&HIWORD(w)==CBN_SELCHANGE){
 bool enabled=SendDlgItemMessage(h,245,CB_GETCURSEL,0,0)!=noBorder;
 EnableWindow(GetDlgItem(h,246),enabled);EnableWindow(GetDlgItem(h,256),enabled);
 int width=readNumber(h,246,100);
 if(width<=0||width>800)setNumber(h,246,editing.stroke100,100,editing.english!=0);
 }
 if(id==241&&HIWORD(w)==CBN_SELCHANGE){selectedPart=int(SendDlgItemMessage(h,241,CB_GETCURSEL,0,0));if(selectedPart<0)selectedPart=2;updatePercent(h);SetFocus(GetDlgItem(h,240));InvalidateRect(GetDlgItem(h,240),nullptr,FALSE);return TRUE;}
 if(id==242||id==243){for(int i=0;i<8;i++)if(i==selectedPart||id==243){editing.dx[i]=editing.dy[i]=0;editing.partSize[i]=Config{}.partSize[i];}updatePercent(h);PostMessage(h,WM_APP+12,0,0);return TRUE;}
 if(id>=250&&id<=256){pickColor(h,id-250);return TRUE;}
 if(id==IDCANCEL){EndDialog(h,id);return TRUE;}
 if(id==IDOK||id==206){
 Config c;if(!readStyle(h,c)){MessageBox(h,editing.english?L"Width 280–1200 px, height 110–480 px, cover 0–400 px, border 0–8 px.":finnish::invalidDimensions,L"Popify",MB_OK);return TRUE;}
 if(id==206)previewCard(c,true);else{draft=c;EndDialog(h,IDOK);}return TRUE;}
 if(HIWORD(w)==EN_CHANGE&&id>=202&&id<=204)CheckDlgButton(h,201,1);
 if(HIWORD(w)==EN_CHANGE||id==201||(id==245&&HIWORD(w)==CBN_SELCHANGE))PostMessage(h,WM_APP+12,0,0);
 return FALSE;
}
void editStyle(HWND h,bool rgb=false){
 editing=draft;
 editing.titles=(int)SendDlgItemMessage(h,114,CB_GETCURSEL,0,0);
 editing.size=(int)SendDlgItemMessage(h,104,CB_GETCURSEL,0,0);
 editing.theme=themeId((int)SendDlgItemMessage(h,103,CB_GETCURSEL,0,0));
 if(editing.size!=3){editing.width=clamp(cardWidth(editing),280,1200);editing.height=clamp(cardHeight({currentTrack(editing),editing,true}),110,480);
 if(editing.shape==4||editing.shape==7)editing.cover=400;}
 editing.screen=(int)SendDlgItemMessage(h,101,CB_GETCURSEL,0,0);
 editing.pos=(int)SendDlgItemMessage(h,102,CB_GETCURSEL,0,0);
 editing.artist=IsDlgButtonChecked(h,106);editing.progress=IsDlgButtonChecked(h,109);
 editing.durationMs=clamp(readNumber(h,105,1000),minDuration,maxDuration);
 oldSize=editing.size==3?1:editing.size;
 if(rgb){editing.theme=4;previewCard(editing);}
 auto result=DialogBox(app,MAKEINTRESOURCE(200),h,styleDialog);styleWindow=nullptr;
 if(result==IDOK){
 SendDlgItemMessage(h,118,CB_SETCURSEL,draft.direction,0);
 SendDlgItemMessage(h,170,CB_SETCURSEL,draft.shape,0);
 SendDlgItemMessage(h,115,TBM_SETPOS,TRUE,draft.alpha);
 SendDlgItemMessage(h,171,TBM_SETPOS,TRUE,draft.radius);
 SetDlgItemText(h,172,(to_wstring(draft.radius)+L" px").c_str());
 CheckDlgButton(h,124,draft.art);CheckDlgButton(h,106,draft.artist);CheckDlgButton(h,109,draft.progress);
 SendDlgItemMessage(h,101,CB_SETCURSEL,draft.screen,0);SendDlgItemMessage(h,102,CB_SETCURSEL,draft.pos,0);
 SendDlgItemMessage(h,103,CB_SETCURSEL,themeRow(draft.theme),0);SendDlgItemMessage(h,104,CB_SETCURSEL,draft.size,0);
 InvalidateRect(GetDlgItem(h,140),nullptr,FALSE);}
}
