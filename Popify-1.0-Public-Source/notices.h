#include <tlhelp32.h>
bool spotifyRunning(){
 HANDLE snapshot=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
 if(snapshot==INVALID_HANDLE_VALUE)return true;
 PROCESSENTRY32 entry{};entry.dwSize=sizeof(entry);bool found=false;
 if(Process32First(snapshot,&entry))do{if(!_wcsicmp(entry.szExeFile,L"Spotify.exe")){found=true;break;}}while(Process32Next(snapshot,&entry));
 CloseHandle(snapshot);return found;
}
void problem(int reason){
 if(previewing||!cfg.popups)return;
 if((reason==Idle||reason==AudioMissing)&&!last.session&&!spotifyRunning())reason=Offline;
 static ULONGLONG previous=0;static int prior=-1;
 if(reason==prior&&GetTickCount64()-previous<2500)return;
 previous=GetTickCount64();prior=reason;
 Config info=cfg;info.pinned=0;info.durationMs=3000;info.artist=1;info.shape=0;info.size=1;info.art=0;info.progress=0;
 for(int i=0;i<8;i++){info.dx[i]=info.dy[i]=0;info.partSize[i]=100;}
 displayCard(statusTrack(reason,cfg.english!=0),info,false,-1);
}
void hints(HWND h){
 HWND tip=CreateWindowEx(WS_EX_TOPMOST,TOOLTIPS_CLASS,nullptr,WS_POPUP|TTS_ALWAYSTIP|TTS_NOPREFIX,0,0,0,0,h,nullptr,app,nullptr);
 SetWindowLongPtr(tip,GWLP_ID,990);
 SetProp(h,L"PerfTip",tip);
 SendMessage(tip,TTM_SETMAXTIPWIDTH,0,335);
 SendMessage(tip,TTM_SETDELAYTIME,TTDT_INITIAL,220);
 for(int i=0;i<5;i++){
 TOOLINFO ti{};ti.cbSize=sizeof(ti);ti.uFlags=TTF_IDISHWND|TTF_SUBCLASS;ti.hwnd=h;ti.uId=(UINT_PTR)GetDlgItem(h,520+i);ti.lpszText=LPSTR_TEXTCALLBACK;
 SendMessage(tip,TTM_ADDTOOL,0,(LPARAM)&ti);}
}
void hintText(NMTTDISPINFO* tip){
 static wstring text;
 int i=GetDlgCtrlID(HWND(tip->hdr.idFrom))-520;if(i<0||i>4)return;
 PCWSTR fi[]={finnish::displayHint,finnish::animationHint,finnish::scrollingHint,finnish::persistentHint,finnish::progressHint};
 PCWSTR en[]={L"Popify draws a separate popup on each display.",L"Motion requires extra frames.",L"Popify redraws the popup as text scrolls.",L"Popify keeps the popup active between tracks.",L"Progress is updated during playback."};
 text=draft.english?L"May affect performance. ":finnish::mayAffectPerformance;
 text+=draft.english?en[i]:fi[i];tip->lpszText=text.data();
}
