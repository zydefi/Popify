#define NOMINMAX
#define WINRT_NO_SOURCE_LOCATION
#include <windows.h>
#include "locales/fi.inc"
#include <commdlg.h>
#pragma comment(lib,"comdlg32.lib")
#include <gdiplus.h>
#include <commctrl.h>
#include <shellapi.h>
#include <shlwapi.h>
#pragma comment(lib,"shlwapi.lib")
#include <shlobj.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <audioclient.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <algorithm>
#include <string>
#include <vector>
#include <memory>

#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
using namespace winrt;
using namespace Windows::Media::Control;
using namespace std;
using Manager=GlobalSystemMediaTransportControlsSessionManager;
using Session=GlobalSystemMediaTransportControlsSession;
using Status=GlobalSystemMediaTransportControlsSessionPlaybackStatus;
HINSTANCE app;
HICON appIcon(int size){
 return (HICON)LoadImage(app,MAKEINTRESOURCE(1),IMAGE_ICON,size,size,LR_SHARED);
}
void setIcons(HWND h){
 SendMessage(h,WM_SETICON,ICON_SMALL,(LPARAM)appIcon(GetSystemMetrics(SM_CXSMICON)));
 SendMessage(h,WM_SETICON,ICON_BIG,(LPARAM)appIcon(GetSystemMetrics(SM_CXICON)));
}
HWND host,dlg;
wstring exeFile,ini;
constexpr UINT TRAY=WM_APP+1, INFO=WM_APP+2, OPEN=WM_APP+3;
#include "numbers.h"
constexpr int maxThemeId=54;
struct Config{
 int screen=1,pos=1,theme=0,size=1,durationMs=4000,artist=1,step=3,start=1,progress=1;
 int direction=0,fadeMs=420,art=1,shape=0,radius=20,dark=1,english=1,popups=1,hideIdle=0;
 int titles=0,x=30,y=30,alpha=100,animation=1,pinned=0;
 int partSize[8]={100,100,100,100,100,100,115,115};
 int dx[8]{},dy[8]{},stroke100=defaultStroke,outline=0x9caea9,pattern=0;
 int alerts[6]={1,1,1,1,0,0},timesMs[6]={4000,4000,1000,1000,4000,4000};
 int width=404,height=144,cover=78;
 int rgb[6]={0x182b28,0x0d1016,0x76efbc,0xffffff,0xbecbc9,0x76efbc};
 int keys[7]={VK_LEFT|0xC00,VK_RIGHT|0xC00,VK_UP|0xC00,VK_DOWN|0xC00};
} cfg;
void config(Config& c,bool save,wstring file=L"",bool themeOnly=false){
 if(file.empty())file=ini;
 auto field=[&](PCWSTR name,int& n,int lo,int hi){
 if(save) check_bool(WritePrivateProfileString(L"Popify",name,to_wstring(n).c_str(),file.c_str()));
 else n=clamp((int)GetPrivateProfileInt(L"Popify",name,n,file.c_str()),lo,hi);
 };
 auto decimal=[&](PCWSTR name,int& n,int scale,int lo,int hi){
 if(save)check_bool(WritePrivateProfileString(L"Popify",name,formatNumber(n,scale).c_str(),file.c_str()));
 else{
 wchar_t buf[40]{};
 if(!GetPrivateProfileString(L"Popify",name,L"",buf,40,file.c_str()))return false;
 int v=scaledNumber(buf,scale);
 if(v<lo||v>hi)return false;n=v;
 }
 return true;};
 if(!themeOnly)decimal(L"Seconds",c.durationMs,1000,minDuration,maxDuration);
 if(!themeOnly){field(L"OffsetX",c.x,0,65535);field(L"OffsetY",c.y,0,65535);}field(L"Opacity",c.alpha,10,100);
 field(L"Direction",c.direction,0,8);field(L"Art",c.art,0,1);field(L"Layout",c.shape,0,7);field(L"Radius",c.radius,0,50);if(!themeOnly){field(L"FadeMs",c.fadeMs,100,3000);field(L"Dark",c.dark,0,1);field(L"English",c.english,0,1);field(L"HideIdle",c.hideIdle,0,1);
 field(L"Animation",c.animation,0,8);field(L"Always",c.pinned,0,1);field(L"Popups",c.popups,0,1);
 field(L"Titles",c.titles,0,2);}field(L"Width",c.width,280,1200);field(L"Height",c.height,110,480);field(L"Cover",c.cover,0,400);
 for(int i=0;i<6;i++)field((L"RGB"+to_wstring(i)).c_str(),c.rgb[i],0,0xffffff);
 for(int i=0;i<8;i++){
 field((L"PartSize"+to_wstring(i)).c_str(),c.partSize[i],50,200);
 field((L"MoveX"+to_wstring(i)).c_str(),c.dx[i],-1200,1200);
 field((L"MoveY"+to_wstring(i)).c_str(),c.dy[i],-480,480);
 if(!themeOnly&&i<6){field((L"Alert"+to_wstring(i)).c_str(),c.alerts[i],0,1);
 if(!decimal((L"Time"+to_wstring(i)).c_str(),c.timesMs[i],1000,minDuration,maxDuration)&&!i)c.timesMs[0]=c.durationMs;}}
 decimal(L"Line",c.stroke100,100,0,800);field(L"Outline",c.outline,0,0xffffff);field(L"Pattern",c.pattern,0,noBorder);
 if(!save&&!c.stroke100){c.pattern=noBorder;c.stroke100=defaultStroke;}
 field(L"Progress",c.progress,0,1);if(!themeOnly){field(L"Screen",c.screen,0,64);field(L"Corner",c.pos,0,4);}field(L"Theme",c.theme,0,maxThemeId);
 field(L"Size",c.size,0,3);field(L"Artist",c.artist,0,1);
 if(themeOnly)return;
 c.durationMs=c.timesMs[0];field(L"Step",c.step,1,50);field(L"Startup",c.start,0,1);
 for(int i=0;i<7;i++) field((L"Key"+to_wstring(i)).c_str(),c.keys[i],0,4095);
 int layout=2;field(L"KeyLayout",layout,1,2);
 
 if(!save&&GetPrivateProfileInt(L"Popify",L"KeyLayout",1,file.c_str())==1&&c.keys[0]==0xc27&&c.keys[1]==0xc25)swap(c.keys[0],c.keys[1]);
}
bool startup(bool enable){
 HKEY k;
 if(RegCreateKeyEx(HKEY_CURRENT_USER,L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",0,nullptr,0,KEY_SET_VALUE,nullptr,&k,nullptr))return false;
 wstring cmd=L"\""+exeFile+L"\" /background";
 auto e=enable?RegSetValueEx(k,L"Popify",0,REG_SZ,(BYTE*)cmd.c_str(),DWORD((cmd.size()+1)*2)):RegDeleteValue(k,L"Popify");
 RegCloseKey(k);return !e||(!enable&&e==ERROR_FILE_NOT_FOUND);
}
struct Display{wstring name; RECT area;bool main;};
vector<Display> displays(){
 vector<Display> v;
 EnumDisplayMonitors(nullptr,nullptr,[](HMONITOR h,HDC,LPRECT,LPARAM p)->BOOL{
 MONITORINFOEX m{};m.cbSize=sizeof(m);
 if(GetMonitorInfo(h,&m))((vector<Display>*)p)->push_back({m.szDevice,m.rcWork,!!(m.dwFlags&1)});
 return TRUE;},(LPARAM)&v);
 sort(v.begin(),v.end(),[](auto&a,auto&b){return a.name<b.name;});return v;
}
#include "visual.h"
bool spotifyProcess(DWORD pid){
 HANDLE p=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,pid);if(!p)return false;
 wchar_t name[2048];DWORD n=2048;bool ok=QueryFullProcessImageName(p,0,name,&n);CloseHandle(p);
 if(!ok)return false;auto tail=wcsrchr(name,L'\\');return tail&&!_wcsicmp(tail+1,L"Spotify.exe");
}
int audioIssue(HRESULT hr){
 if(hr==AUDCLNT_E_SERVICE_NOT_RUNNING)return ServiceOff;
 if(hr==AUDCLNT_E_DEVICE_INVALIDATED)return DeviceGone;
 return MixerError;
}
int mixerIssue=AudioMissing;
int volume(int delta,int* before){
 mixerIssue=AudioMissing;
 int result=-1;
 auto mm=create_instance<IMMDeviceEnumerator>(__uuidof(MMDeviceEnumerator));
 com_ptr<IMMDeviceCollection> devices;check_hresult(mm->EnumAudioEndpoints(eRender,DEVICE_STATE_ACTIVE,devices.put()));
 UINT count=0;check_hresult(devices->GetCount(&count));if(!count)mixerIssue=NoOutput;
 for(UINT i=0;i<count;i++){
 com_ptr<IMMDevice>d;com_ptr<IAudioSessionManager2>m;com_ptr<IAudioSessionEnumerator>list;
 HRESULT hr=devices->Item(i,d.put());
 if(SUCCEEDED(hr))hr=d->Activate(__uuidof(IAudioSessionManager2),CLSCTX_ALL,nullptr,m.put_void());
 if(SUCCEEDED(hr))hr=m->GetSessionEnumerator(list.put());
 if(FAILED(hr)){mixerIssue=audioIssue(hr);continue;}
 int total=0;list->GetCount(&total);
 for(int j=0;j<total;j++){
 com_ptr<IAudioSessionControl>s;if(FAILED(list->GetSession(j,s.put())))continue;
 auto s2=s.try_as<IAudioSessionControl2>();DWORD pid=0;
 if(!s2||FAILED(s2->GetProcessId(&pid))||!spotifyProcess(pid))continue;
 auto vol=s.try_as<ISimpleAudioVolume>();float level=0;
 if(!vol){mixerIssue=MixerError;continue;}
 hr=vol->GetMasterVolume(&level);if(FAILED(hr)){mixerIssue=audioIssue(hr);continue;}
 int next=clamp(int(level*100+.5f)+delta,0,100);
 if(delta){
 hr=vol->SetMasterVolume(next/100.f,nullptr);if(FAILED(hr)){mixerIssue=audioIssue(hr);continue;}
 BOOL muted=FALSE;mixerIssue=SUCCEEDED(vol->GetMute(&muted))&&muted?Muted:-1;}
 result=next;if(before)*before=int(level*100+.5f);
 }}
 return result;
}

#include "notices.h"
constexpr UINT REFRESH=WM_APP+4;
void update(Track a){
 bool same=a.title==last.title&&a.artist==last.artist;
 static bool ending=false,hadSession=false;
 bool started=a.session&&!hadSession;hadSession=a.session;
 if(!same||a.duration-a.elapsed()>12)ending=false;
 bool nearEnd=a.playing&&a.duration>10&&a.duration-a.elapsed()<=10&&!ending;
 if(nearEnd)ending=true;
 int event=!same?0:a.playing?1:2;
 bool notify=!a.title.empty()&&(a.playing?(!same||!last.playing):(same&&last.playing));
 if(same&&!a.cover)a.cover=last.cover;
 if(same&&last.playing&&!a.playing&&a.duration>0&&a.position==last.position)a.position=last.elapsed();
 if(same&&a.duration==0&&last.duration>0){a.duration=last.duration;a.position=last.elapsed();}
 if(a.title.empty()&&a.issue<0){
 if(a.session)a.issue=a.playing?MetadataMissing:Idle;
 else if(!last.title.empty()||last.session||previewing||cfg.pinned||last.issue!=Offline)
 a.issue=spotifyRunning()?Idle:Offline;
 else a.issue=Offline;}
 bool lost=(!last.title.empty()&&a.title.empty())||(last.session&&!a.session&&a.issue==Offline);
 bool changed=last.issue!=a.issue||!same||last.playing!=a.playing||bool(last.cover)!=bool(a.cover);
 last=a;
 if(previewing){
 if(changed||a.playing){
 if(changed)previewVolume=a.title.empty()?-1:mixerLevel();
 if(dlg)InvalidateRect(GetDlgItem(dlg,140),nullptr,FALSE);
 if(styleWindow)InvalidateRect(GetDlgItem(styleWindow,240),nullptr,FALSE);
 for(HWND win:cards){
 auto shown=(Card*)GetWindowLongPtr(win,GWLP_USERDATA);
 shown->song=currentTrack(shown->c);
 if(changed){shown->level=previewVolume;shown->initial=-1;shown->born=GetTickCount64();}
 redrawPopup(win);}
 if(changed&&!cards.empty()){
 auto shown=(Card*)GetWindowLongPtr(cards.front(),GWLP_USERDATA);
 KillTimer(host,3);
 if(shown->travel>0)SetTimer(host,3,33,nullptr);
 else if(a.playing&&a.duration>0&&shown->c.progress)SetTimer(host,3,250,nullptr);}
 }
 return;}
 if(!cfg.popups)return;
 if(cfg.pinned&&(changed||cards.empty())){
 if(a.title.empty()&&cfg.hideIdle){hide();return;}
 if(a.title.empty())displayCard(currentTrack(cfg),cfg,true,-1,false);
 else displayCard(a,cfg,true,-1,false);
 return;}
 if(lost||((a.issue==MediaDenied||a.issue==MediaError||a.issue==MetadataMissing)&&changed)){hide();problem(a.issue);return;}
 if(notify&&cfg.alerts[event]){auto options=cfg;options.durationMs=cfg.timesMs[event];displayCard(a,options);return;}
 if(started&&cfg.alerts[4]){auto c=cfg;c.durationMs=c.timesMs[4];show(L"Spotify",cfg.english?L"Connected":finnish::connected,c);return;}
 if(nearEnd&&cfg.alerts[5]){auto c=cfg;c.durationMs=c.timesMs[5];displayCard(a,c);return;}
 if(changed&&!same&&!cfg.pinned){hide();return;}
 for(auto h:cards){
 auto card=(Card*)GetWindowLongPtr(h,GWLP_USERDATA);
 if(card&&card->music&&card->song.issue<0&&card->song.title==a.title&&card->song.artist==a.artist){
 if(!card->song.duration&&a.duration){displayCard(a,card->c);return;}
 card->song=a;
 if(!cfg.pinned||changed||card->level<0)card->level=mixerLevel();
 if(changed||a.playing)redrawPopup(h);}
 }
}
bool busy=false;
int pendingVolume=-1,pendingBefore=-1;
ULONGLONG pendingTime=0;
fire_and_forget media(int action){
 co_await resume_background();
 try{
 static Manager manager=Manager::RequestAsync().get();
 Session chosen=nullptr;bool playing=false;
 for(auto const& s:manager.GetSessions()){
 wstring id(s.SourceAppUserModelId());
 if(_wcsicmp(id.c_str(),L"Spotify.exe") && _wcsicmp(id.c_str(),L"Spotify") && _wcsnicmp(id.c_str(),L"SpotifyAB.SpotifyMusic_",23) && _wcsicmp(PathFindFileName(id.c_str()),L"Spotify.exe") && _wcsicmp(id.c_str(),L"Spotify.Spotify"))continue;
 chosen=s;playing=s.GetPlaybackInfo().PlaybackStatus()==Status::Playing;if(playing)break;
 }
 if(action<0){
 auto info=make_unique<Track>();
  static Session watched=nullptr;
 static event_token token{};
 if(watched!=chosen){
 if(watched)try{watched.PlaybackInfoChanged(token);}catch(...){}
 watched=nullptr;
 if(chosen)try{token=chosen.PlaybackInfoChanged([](auto const&,auto const&){PostMessage(host,REFRESH,0,0);});watched=chosen;}catch(...){}
 }
 if(chosen){
 info->session=true;auto props=chosen.TryGetMediaPropertiesAsync().get();
 if(props){info->cover=readCover(props);info->title=props.Title();info->artist=props.Artist();} auto playback=chosen.GetPlaybackInfo();
 info->playing=playback.PlaybackStatus()==Status::Playing;
 if(!info->playing&&playback.PlaybackStatus()!=Status::Paused){info->title.clear();info->artist.clear();info->cover.reset();}
 try{
 auto timeline=chosen.GetTimelineProperties();
 if(timeline){
 double duration=(timeline.EndTime()-timeline.StartTime()).count()/1e7;
 if(duration>0&&duration<604800){
 info->duration=duration;
 info->position=(timeline.Position()-timeline.StartTime()).count()/1e7;
 double age=(winrt::clock::now()-timeline.LastUpdatedTime()).count()/1e7;
 if(info->playing&&age>=0&&age<duration&&info->position+age<=duration)info->position+=age;
 info->stamp=GetTickCount64();
 }}
 }catch(...){}
 }
 if(PostMessage(host,INFO,0,(LPARAM)info.get()))info.release();
  }else if(!chosen)PostMessage(host,INFO,1,Idle);
 else{
 auto controls=chosen.GetPlaybackInfo().Controls();
 if(action==0&&!controls.IsNextEnabled())PostMessage(host,INFO,1,NextBlocked);
 else if(action==4&&!controls.IsPreviousEnabled())PostMessage(host,INFO,1,PreviousBlocked);
 else if(!(action==4?chosen.TrySkipPreviousAsync().get():action?chosen.TryTogglePlayPauseAsync().get():chosen.TrySkipNextAsync().get()))
 PostMessage(host,INFO,1,action==1?ToggleFailed:CommandFailed);}
 }catch(hresult_error const& e){PostMessage(host,INFO,action<0?2:1,e.code()==E_ACCESSDENIED?MediaDenied:MediaError);}
 catch(...){PostMessage(host,INFO,action<0?2:1,MediaError);}
}
DWORD keyError;
bool bindKeys(Config c){
 keyError=0;bool ok=true;
 for(int i=0;i<7;i++)UnregisterHotKey(host,10+i);
 for(int i=0;i<7;i++){
 int k=c.keys[i],m=HIBYTE(k);
 if(!LOBYTE(k))continue;
 int flags=((m&1)?MOD_SHIFT:0)|((m&2)?MOD_CONTROL:0)|((m&4)?MOD_ALT:0);
 if(!RegisterHotKey(host,10+i,flags|(i<2?MOD_NOREPEAT:0),LOBYTE(k))){
 ok=false;keyError=GetLastError();if(!keyError)keyError=ERROR_HOTKEY_ALREADY_REGISTERED;
 }}
 return ok;
}
bool recordingShortcut=false;
LRESULT CALLBACK recordKey(HWND item,UINT msg,WPARAM w,LPARAM l,UINT_PTR,DWORD_PTR){
 // Allow Tab navigation unless the user explicitly clicks to record Tab.
 if(msg==WM_LBUTTONDOWN)SetProp(item,L"CaptureTab",(HANDLE)1);
 if(msg==WM_GETDLGCODE&&l){
 auto key=reinterpret_cast<MSG*>(l);
 if(key->wParam==VK_TAB&&!GetProp(item,L"CaptureTab"))return 0;
 return DLGC_WANTALLKEYS;
 }
 if(msg==WM_RBUTTONUP||msg==WM_CONTEXTMENU){
 RemoveProp(item,L"CaptureTab");
 SendMessage(item,HKM_SETHOTKEY,0,0);return 0;
 }
 if(msg==WM_KEYDOWN||msg==WM_SYSKEYDOWN){
 if(w==VK_CONTROL||w==VK_SHIFT||w==VK_MENU||w==VK_LWIN||w==VK_RWIN)return 0;
 if(w==0||w>=255||w==VK_PROCESSKEY||w==VK_PACKET)return 0;
 int mods=(GetKeyState(VK_CONTROL)<0?HOTKEYF_CONTROL:0)|
          (GetKeyState(VK_SHIFT)<0?HOTKEYF_SHIFT:0)|
          (GetKeyState(VK_MENU)<0?HOTKEYF_ALT:0)|
          ((l&(1L<<24))?HOTKEYF_EXT:0);
 RemoveProp(item,L"CaptureTab");
 SendMessage(item,HKM_SETHOTKEY,MAKEWORD(w,mods),0);
 return 0;
 }
 if(msg==WM_KEYUP||msg==WM_SYSKEYUP||msg==WM_CHAR||msg==WM_SYSCHAR||msg==WM_DEADCHAR||msg==WM_SYSDEADCHAR)return 0;
 if(msg==WM_SETFOCUS){
 recordingShortcut=true;
 for(int i=0;i<7;i++)UnregisterHotKey(host,10+i);
 }else if(msg==WM_KILLFOCUS&&recordingShortcut){
 RemoveProp(item,L"CaptureTab");
 recordingShortcut=false;
 if(previewing)bindKeys(cfg);
 }
 return DefSubclassProc(item,msg,w,l);
}
#include <uxtheme.h>
#include "custom.h"
#include "preferences.h"
#include "panel.h"
#include "language.h"
void refreshPreview(bool animate){
 if(!previewing||!dlg||dragged)return;
 auto sel=[](int id){return max(0,(int)SendDlgItemMessage(dlg,id,CB_GETCURSEL,0,0));};
 draft.shape=sel(170);draft.dark=IsDlgButtonChecked(dlg,181);draft.english=sel(180);
 draft.screen=sel(101);draft.pos=sel(102);draft.theme=themeId(sel(103));draft.size=sel(104);draft.titles=sel(114);
 draft.direction=sel(118);draft.art=IsDlgButtonChecked(dlg,124);draft.hideIdle=IsDlgButtonChecked(dlg,125);
 draft.fadeMs=clamp(int(GetDlgItemInt(dlg,119,nullptr,FALSE)),100,3000);
 draft.animation=sel(117);draft.pinned=IsDlgButtonChecked(dlg,116);draft.popups=IsDlgButtonChecked(dlg,507);
 draft.alpha=(int)SendDlgItemMessage(dlg,115,TBM_GETPOS,0,0);
 draft.artist=IsDlgButtonChecked(dlg,106);draft.progress=IsDlgButtonChecked(dlg,109);
 EnableWindow(GetDlgItem(dlg,125),draft.pinned);
 InvalidateRect(GetDlgItem(dlg,103),nullptr,TRUE);
 for(int i=0;i<6;i++)EnableWindow(GetDlgItem(dlg,i?510+i:105),!draft.pinned);
 EnableWindow(GetDlgItem(dlg,119),draft.animation!=0);
 SetDlgItemText(dlg,137,(to_wstring(draft.alpha)+L" %").c_str());
 InvalidateRect(GetDlgItem(dlg,140),nullptr,FALSE);
 previewCard(draft,animate);
}
void closeSettings(HWND h){
 longSince=0;KillTimer(h,73);recordingShortcut=false;previewing=false;hide();dlg=nullptr;DestroyWindow(h);bindKeys(cfg);
 if(cfg.pinned&&(!cfg.hideIdle||!last.title.empty()))displayCard(currentTrack(cfg),cfg,true,-1,false);
}
void populate(HWND h,Config c){
 draft=c;longSince=0;
 translate(h,c.english);
 SendDlgItemMessage(h,170,CB_SETCURSEL,c.shape,0);CheckDlgButton(h,181,c.dark);SendDlgItemMessage(h,180,CB_SETCURSEL,c.english,0);
 SendDlgItemMessage(h,171,TBM_SETRANGE,TRUE,MAKELONG(0,50));SendDlgItemMessage(h,171,TBM_SETPOS,TRUE,c.radius);
 SetDlgItemText(h,172,(to_wstring(c.radius)+L" px").c_str());KillTimer(h,73);
 SendDlgItemMessage(h,118,CB_SETCURSEL,c.direction,0);CheckDlgButton(h,124,c.art);CheckDlgButton(h,125,c.hideIdle);
 SetDlgItemInt(h,119,c.fadeMs,FALSE);
 SendDlgItemMessage(h,115,TBM_SETRANGE,TRUE,MAKELONG(10,100));
 SendDlgItemMessage(h,115,TBM_SETPOS,TRUE,c.alpha);
 CheckDlgButton(h,507,c.popups);CheckDlgButton(h,116,c.pinned);SendDlgItemMessage(h,117,CB_SETCURSEL,c.animation,0);
 SendDlgItemMessage(h,114,CB_SETCURSEL,c.titles,0);
 int values[]={c.screen,c.pos,themeRow(c.theme),c.size};
 for(int i=0;i<4;i++)SendDlgItemMessage(h,101+i,CB_SETCURSEL,values[i],0);
 for(int i=0;i<7;i++)SendDlgItemMessage(h,(i<4?110+i:156+i),HKM_SETHOTKEY,c.keys[i],0);
 for(int i=0;i<6;i++){CheckDlgButton(h,501+i,c.alerts[i]);setNumber(h,i?510+i:105,c.timesMs[i],1000,c.english!=0);}
 SetDlgItemInt(h,107,c.step,FALSE);
 CheckDlgButton(h,109,c.progress);InvalidateRect(GetDlgItem(h,140),nullptr,FALSE);CheckDlgButton(h,106,c.artist);CheckDlgButton(h,108,c.start);
}
INT_PTR CALLBACK settings(HWND h,UINT msg,WPARAM w,LPARAM l){
 if(auto result=panel(h,msg,w,l))return result;
 if(msg==WM_NOTIFY&&((NMHDR*)l)->code==TTN_GETDISPINFO){hintText((NMTTDISPINFO*)l);return TRUE;}
 if(msg==WM_INITDIALOG){setIcons(h);hints(h);setupThemeList(h);
 SendDlgItemMessage(h,174,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(6,5));
 dlg=h;
 for(int i=0;i<7;i++)SetWindowSubclass(GetDlgItem(h,i<4?110+i:156+i),recordKey,88,0);
 auto add=[&](int id,PCWSTR text){SendDlgItemMessage(h,id,CB_ADDSTRING,0,(LPARAM)text);};
 int i=int(displays().size());
 for(int row=0;row<int(size(themes));row++)add(103,themes[themeId(row)].name);
 SendDlgItemMessage(h,103,CB_SETMINVISIBLE,4,0);
 SendDlgItemMessage(h,103,CB_SETITEMHEIGHT,0,MulDiv(58,GetDpiForWindow(h),96));
 SendDlgItemMessage(h,103,CB_SETITEMHEIGHT,WPARAM(-1),MulDiv(36,GetDpiForWindow(h),96));
 add(180,finnish::languageName);add(180,L"English");
 SendDlgItemMessage(h,174,EM_SETCUEBANNER,0,(LPARAM)L"Search");
 scanThemes(h);SetTimer(h,74,2000,nullptr);
 Config c=cfg;if(c.screen>i)c.screen=1;populate(h,c);selectPage(h,0);previewing=true;refreshPreview();return TRUE;}
 
 if(msg==WM_CLOSE||(msg==WM_COMMAND&&LOWORD(w)==IDCANCEL)){closeSettings(h);return TRUE;}
 if(msg==WM_TIMER&&w==74){if(page==5)statusText(h);return TRUE;}
 if(msg==WM_TIMER&&w==73){
 if(longSince&&GetTickCount64()-longSince>=14000){KillTimer(h,73);longSince=0;refreshPreview();}
 else InvalidateRect(GetDlgItem(h,140),nullptr,FALSE);
 return TRUE;}
 if(msg==WM_APP+12){refreshPreview();return TRUE;}
 if(msg==WM_HSCROLL){
 if(HWND(l)==GetDlgItem(h,171)){
 draft.radius=int(SendDlgItemMessage(h,171,TBM_GETPOS,0,0));
 SetDlgItemText(h,172,(to_wstring(draft.radius)+L" px").c_str());
 for(HWND win:cards){
 auto card=(Card*)GetWindowLongPtr(win,GWLP_USERDATA);
 card->c.radius=draft.radius;redrawPopup(win);}
 InvalidateRect(GetDlgItem(h,140),nullptr,FALSE);return TRUE;}
 draft.alpha=(int)SendDlgItemMessage(h,115,TBM_GETPOS,0,0);
 SetDlgItemText(h,137,(to_wstring(draft.alpha)+L" %").c_str());
 KillTimer(host,6);appearStart=0;
 for(auto win:cards)popupAlpha(win,opacity(draft));
 return TRUE;}
 if(msg!=WM_COMMAND)return FALSE;
 int id=LOWORD(w);
  if(id==175||(id==IDOK&&GetFocus()==GetDlgItem(h,174))){findOption(h);return TRUE;}
 
 if(id==181||(id==180&&HIWORD(w)==CBN_SELCHANGE)){
 refreshPreview();translate(h,draft.english);selectPage(h,page);RedrawWindow(h,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);return TRUE;}
 if(id==170&&HIWORD(w)==CBN_SELCHANGE){
 for(int i=0;i<8;i++)draft.dx[i]=draft.dy[i]=0;
 int shape=int(SendDlgItemMessage(h,170,CB_GETCURSEL,0,0));
 if(draft.size==3&&draft.shape!=shape)SendDlgItemMessage(h,104,CB_SETCURSEL,1,0);
 draft.radius=shape==2||shape==5?50:20;
 SendDlgItemMessage(h,171,TBM_SETPOS,TRUE,draft.radius);
 SetDlgItemText(h,172,(to_wstring(draft.radius)+L" px").c_str());refreshPreview();return TRUE;}
 if(id==177||id==178||id==182||id==183||(id==179&&HIWORD(w)==CBN_SELCHANGE)){
 bool theme=id<180,save=id==177||id==182;
 try{
 Config value=draft;readInputs(h,value);
 wstring file;
 if(id==179){int index=int(SendDlgItemMessage(h,179,CB_GETCURSEL,0,0));if(index<=0)return TRUE;file=themeFiles.at(index-1);}

 else file=fileDialog(h,theme,save);
 if(file.empty())return TRUE;
 if(save&&!theme&&any_of(begin(value.timesMs),end(value.timesMs),[](int v){return v<minDuration||v>maxDuration;})){selectPage(h,2);MessageBox(h,value.english?L"Check notification durations.":finnish::checkNotificationDurations,L"Popify",MB_OK);return TRUE;}
 if(save){exportFile(value,file.c_str(),theme);if(theme)scanThemes(h,file);}
 else{
 loadFile(value,file,theme);
 if(value.screen>int(displays().size()))value.screen=1;
 populate(h,value);selectPage(h,page);refreshPreview();}
 }catch(...){MessageBox(h,draft.english?L"Check the file and folder permissions.":finnish::checkTheFileAndFolderPermissions,L"Popify",MB_OK);}
 return TRUE;}
 if(id>=150&&id<=155&&id!=154){bool reset=longSince!=0;longSince=0;KillTimer(h,73);selectPage(h,id-150);if(reset)refreshPreview();return TRUE;}
 if(id==123||(id==114&&(HIWORD(w)==CBN_SELCHANGE||HIWORD(w)==CBN_SELENDOK))){if(!last.title.empty()){longSince=GetTickCount64();SetTimer(h,73,33,nullptr);}refreshPreview();return TRUE;}
 if(id==507||id==124||id==125||(HIWORD(w)==CBN_SELCHANGE)||(LOWORD(w)==106||LOWORD(w)==109||LOWORD(w)==116)){refreshPreview(LOWORD(w)==117);return TRUE;}
 if(id==122||id==126){editStyle(h,id==126);refreshPreview();return TRUE;}
 
 if(LOWORD(w)==121){if(MessageBox(h,draft.english?L"Reset all tabs to their defaults?":finnish::resetAllTabsToTheirDefaults,L"Popify",MB_YESNO|MB_DEFBUTTON2)==IDYES){populate(h,Config{});selectPage(h,page);refreshPreview();}return TRUE;}
 if(LOWORD(w)!=IDOK&&LOWORD(w)!=120)return FALSE;
 Config c=draft;
 auto selection=[&](int id){return (int)SendDlgItemMessage(h,id,CB_GETCURSEL,0,0);};
 c.screen=selection(101);c.pos=selection(102);c.theme=themeId(selection(103));c.size=selection(104);c.titles=selection(114);
 
 c.progress=IsDlgButtonChecked(h,109);c.artist=IsDlgButtonChecked(h,106);c.start=IsDlgButtonChecked(h,108);
 for(int i=0;i<7;i++)c.keys[i]=(int)SendDlgItemMessage(h,(i<4?110+i:156+i),HKM_GETHOTKEY,0,0);
 c.fadeMs=GetDlgItemInt(h,119,nullptr,FALSE);
 readInputs(h,c);
 for(int i=0;i<6;i++)if(c.timesMs[i]<minDuration||c.timesMs[i]>maxDuration){selectPage(h,2);SetFocus(GetDlgItem(h,i?510+i:105));MessageBox(h,c.english?L"Enter 0.1–20 seconds, for example 1.25.":finnish::invalidDuration,L"Popify",MB_OK);return TRUE;}
 if(c.animation&&(c.fadeMs<100||c.fadeMs>3000)){selectPage(h,0);MessageBox(h,c.english?L"Choose a fade time between 100 and 3000 ms.":finnish::chooseAFadeTimeBetween100And3000Ms,L"Popify",MB_OK);return TRUE;}
 if(!c.animation)c.fadeMs=clamp(c.fadeMs,100,3000);
 if(c.step<1||c.step>50){selectPage(h,3);MessageBox(h,c.english?L"Check duration and volume step.":finnish::checkDurationAndVolumeStep,L"Popify",MB_OK);return TRUE;}
 if(LOWORD(w)==120){refreshPreview(true);return TRUE;}
 for(int i=0;i<7;i++)for(int j=0;j<i;j++)if(c.keys[i]&&((c.keys[i]&0x7ff)==(c.keys[j]&0x7ff))){selectPage(h,3);MessageBox(h,c.english?L"Duplicate shortcut.":finnish::duplicateShortcut,L"Popify",MB_OK);return TRUE;}
 if(!bindKeys(c)){
 if(!equal(begin(c.keys),end(c.keys),begin(cfg.keys))&&keyError!=ERROR_ACCESS_DENIED){
 bindKeys(cfg);MessageBox(h,c.english?L"Windows could not register this shortcut. Another app may be using it. Try a different key.":finnish::invalidShortcut,L"Popify",MB_OK);return TRUE;}
 MessageBox(h,c.english?L"Some shortcuts are unavailable. Settings will still be saved.":finnish::partialRegistration,L"Popify",MB_OK|MB_ICONWARNING);}
 try{if(GetFileAttributes(ini.c_str())!=INVALID_FILE_ATTRIBUTES)check_bool(CopyFile(ini.c_str(),(ini+L".bak").c_str(),FALSE));
 config(c,true);cfg=c;if(!startup(c.start))MessageBox(h,c.english?L"Unable to change launch at sign-in.":finnish::unableToChangeLaunchAtSignIn,L"Popify",MB_OK);
 closeSettings(h);}catch(...){bindKeys(cfg);MessageBox(h,c.english?L"Unable to save settings.":finnish::unableToSaveSettings,L"Popify",MB_OK);}
 return TRUE;
}
void openSettings(){
 if(!dlg)CreateDialog(app,MAKEINTRESOURCE(100),nullptr,settings);
 ShowWindow(dlg,SW_SHOWNORMAL);SetForegroundWindow(dlg);
}
NOTIFYICONDATA icon{};
UINT taskbar;
LRESULT CALLBACK events(HWND h,UINT msg,WPARAM w,LPARAM l){
 if(taskbar&&msg==taskbar)Shell_NotifyIcon(NIM_ADD,&icon);
 switch(msg){
 case OPEN:openSettings();break;
 case TRAY:
 if(l==WM_LBUTTONUP)openSettings();
 if(l==WM_RBUTTONUP){
 auto menu=CreatePopupMenu();AppendMenu(menu,0,1,cfg.english?L"Settings…":finnish::settings);AppendMenu(menu,cfg.popups?0:MF_GRAYED,2,cfg.english?L"Show track":finnish::showTrack);AppendMenu(menu,0,3,cfg.english?L"Quit":finnish::quit);
 POINT pt;GetCursorPos(&pt);SetForegroundWindow(h);
 int id=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_RIGHTBUTTON,pt.x,pt.y,0,h,nullptr);DestroyMenu(menu);
 if(id==1)openSettings();if(id==2&&!previewing){if(last.title.empty())problem(last.issue>=0&&last.issue!=Checking?last.issue:Idle);else displayCard(last,cfg);}if(id==3)DestroyWindow(h);}
 break;
 case REFRESH:SetTimer(host,1,80,nullptr);break;
 case WM_TIMER:
 if(w==6){if(!dragged)appear();return 0;}
 if(w==5){
 bool moving=false;
 for(HWND win:cards){
 auto a=(Card*)GetWindowLongPtr(win,GWLP_USERDATA);
 if(a&&GetTickCount64()-a->changed<160)moving=true;
 redrawPopup(win);}
 if(!moving)KillTimer(host,5);
 break;}
 if(w==3){for(auto card:cards)redrawPopup(card);break;}
 if(w==4){fade();break;}
 if(w==2){KillTimer(host,2);if(previewing)break;
 if(cfg.pinned){if(!cards.empty()&&!((Card*)GetWindowLongPtr(cards.front(),GWLP_USERDATA))->music){hide();update(last);}break;}
 if(!cfg.animation){hide();break;}fadeStart=GetTickCount64();if(!SetTimer(host,4,16,nullptr))hide();}else if(!busy){busy=true;media(-1);}break;
 case INFO:
 if(w==1){problem(l?int(l):CommandFailed);break;}
 busy=false;
 if(w==2){Track failed;failed.issue=int(l);update(failed);SetTimer(host,1,5000,nullptr);}
 if(w==0){
 unique_ptr<Track> a((Track*)l);
 SetTimer(host,1,a->title.empty()?3500:1000,nullptr);
 update(*a);
 if(pendingVolume>=0&&last.title.empty()&&GetTickCount64()-pendingTime>1200){pendingVolume=-1;problem(1);}
 if(pendingVolume>=0&&!last.title.empty()){
 if(GetTickCount64()-pendingTime<2500)animateVolume(pendingBefore,pendingVolume);
 pendingVolume=-1;}
 }break;
 case WM_HOTKEY:{
 if(recordingShortcut)break;
 int id=(int)w-10;
  if(id==5){if(previewing){SetTimer(host,1,50,nullptr);break;}if(!last.title.empty())displayCard(last,cfg);else problem(last.issue>=0&&last.issue!=Checking?last.issue:Idle);break;}
 if(id==6){if(last.title.empty()){problem(last.issue>=0&&last.issue!=Checking?last.issue:Idle);break;}
 if(!last.title.empty()){
 wstring value=last.artist.empty()?last.title:last.artist+L" – "+last.title;
 size_t count=(value.size()+1)*sizeof(wchar_t);
 bool copied=false,opened=false;HGLOBAL block=GlobalAlloc(GMEM_MOVEABLE,count);
 if(block){if(auto data=GlobalLock(block)){memcpy(data,value.c_str(),count);GlobalUnlock(block);
 if(OpenClipboard(h)){opened=true;if(EmptyClipboard()&&SetClipboardData(CF_UNICODETEXT,block)){block=nullptr;copied=true;}CloseClipboard();}}
 if(block)GlobalFree(block);}
 if(!copied)problem(!opened&&GetOpenClipboardWindow()?ClipboardBusy:CopyFailed);
 }break;}
 if(id<2||id==4){media(id);SetTimer(host,1,150,nullptr);}
 else{int v=-1,before=-1;try{v=volume(id==2?cfg.step:-cfg.step,&before);}catch(hresult_error const&e){mixerIssue=audioIssue(e.code());}catch(...){mixerIssue=MixerError;}
 if(v<0||mixerIssue==Muted)problem(mixerIssue);else if(previewing||(cfg.popups&&(cfg.alerts[3]||cfg.pinned))){
 if(last.title.empty()){pendingVolume=v;pendingBefore=before;pendingTime=GetTickCount64();SetTimer(host,1,50,nullptr);}
 else animateVolume(before,v);}
 }
 break;}
 case WM_DESTROY:hide();Shell_NotifyIcon(NIM_DELETE,&icon);PostQuitMessage(0);break;
 default:return DefWindowProc(h,msg,w,l);}
 return 0;
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR arg,int){
 ULONG_PTR gdip;g::GdiplusStartupInput input;g::GdiplusStartup(&gdip,&input,nullptr);
 app=instance;init_apartment(apartment_type::single_threaded);
 SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
 INITCOMMONCONTROLSEX cc{sizeof(cc),ICC_HOTKEY_CLASS|ICC_STANDARD_CLASSES|ICC_BAR_CLASSES};InitCommonControlsEx(&cc);
 wchar_t buf[32768];GetModuleFileName(nullptr,buf,32768);exeFile=buf;
 ini=exeFile.substr(0,exeFile.find_last_of(L'\\')+1)+L"Popify.ini";

 bool background=!_wcsicmp(arg,L"/background");
 {
 CreateMutex(nullptr,FALSE,L"Local\\PopifyNative");
 if(GetLastError()==ERROR_ALREADY_EXISTS){if(!background)PostMessage(FindWindow(L"PopifyHost",nullptr),OPEN,0,0);return 0;}}
 WNDCLASS wc{};wc.hIcon=appIcon(GetSystemMetrics(SM_CXICON));wc.hInstance=app;wc.lpfnWndProc=events;wc.lpszClassName=L"PopifyHost";RegisterClass(&wc);
 wc.lpfnWndProc=paint;wc.lpszClassName=L"PopifyCard";RegisterClass(&wc);
 host=CreateWindow(L"PopifyHost",L"Popify",WS_POPUP,0,0,0,0,nullptr,nullptr,app,nullptr);
 if(!host)return 1;
 bool first=GetFileAttributes(ini.c_str())==INVALID_FILE_ATTRIBUTES;
 config(cfg,false);
 taskbar=RegisterWindowMessage(L"TaskbarCreated");
 icon.cbSize=sizeof(icon);icon.hWnd=host;icon.uID=1;icon.uFlags=NIF_ICON|NIF_TIP|NIF_MESSAGE;icon.uCallbackMessage=TRAY;
 icon.hIcon=appIcon(GetSystemMetrics(SM_CXSMICON));wcscpy_s(icon.szTip,L"Popify • Spotify");Shell_NotifyIcon(NIM_ADD,&icon);
 bindKeys(cfg);
 bool autostart=!cfg.start||startup(true);
 
 if(first){try{config(cfg,true);}catch(...){if(!background)MessageBox(host,cfg.english?L"Unable to save settings. Extract Popify to a writable folder.":finnish::folderNotWritable,L"Popify",MB_OK);}}
 if(!autostart&&!background)MessageBox(host,cfg.english?L"Windows blocked launch at sign-in. Check the Application tab and save again.":finnish::startupBlocked,L"Popify",MB_OK|MB_ICONWARNING);
 if(!background)openSettings();else if(cfg.pinned&&!cfg.hideIdle)displayCard(currentTrack(cfg),cfg);
 busy=true;media(-1);
 MSG m;while(GetMessage(&m,nullptr,0,0)>0){if(!dlg||!IsDialogMessage(dlg,&m)){TranslateMessage(&m);DispatchMessage(&m);}}
 return 0;
}
