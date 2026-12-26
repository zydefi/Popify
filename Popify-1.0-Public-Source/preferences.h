#include <filesystem>
namespace fs=std::filesystem;
fs::path themeFolder(){return fs::path(ini).parent_path()/L"Themes";}
vector<wstring> themeFiles;
void themePrompt(HWND h,bool english){
 HWND list=GetDlgItem(h,179);bool empty=themeFiles.empty();
 auto sel=SendMessage(list,CB_GETCURSEL,0,0);
 if(SendMessage(list,CB_GETCOUNT,0,0)>int(themeFiles.size()))SendMessage(list,CB_DELETESTRING,0,0);
 PCWSTR hint=empty?(english?L"No saved themes":finnish::noSavedThemes):(english?L"Select a theme":finnish::selectATheme);
 SendMessage(list,CB_INSERTSTRING,0,(LPARAM)hint);
 SendMessage(list,CB_SETCURSEL,sel>0?sel:0,0);
 EnableWindow(list,!empty);
}
void scanThemes(HWND h,wstring selected=L""){
 themeFiles.clear();SendDlgItemMessage(h,179,CB_RESETCONTENT,0,0);
 error_code ec;
 // Include themes saved by earlier releases without renaming user files.
 for(const auto& folder:{themeFolder(),fs::path(ini).parent_path()/finnish::legacyFolder}){
 fs::directory_iterator it(folder,ec),end;
 for(;!ec&&it!=end;it.increment(ec)){
 const auto& entry=*it;
 if(ec||!entry.is_regular_file(ec)||entry.path().extension()!=L".poptheme")continue;
 themeFiles.push_back(entry.path().wstring());}}
 sort(themeFiles.begin(),themeFiles.end());
 SendDlgItemMessage(h,179,CB_ADDSTRING,0,(LPARAM)L"");
 for(auto const& name:themeFiles){
 auto index=SendDlgItemMessage(h,179,CB_ADDSTRING,0,(LPARAM)fs::path(name).stem().c_str());
 if(name==selected)SendDlgItemMessage(h,179,CB_SETCURSEL,index,0);}
 themePrompt(h,draft.english!=0);}
wstring fileDialog(HWND owner,bool theme,bool save){
 wchar_t name[MAX_PATH]{};
 wstring folder=theme?themeFolder().wstring():fs::path(ini).parent_path().wstring();
 if(theme&&save)fs::create_directories(folder);
 OPENFILENAME pick{};pick.lStructSize=sizeof(pick);pick.hwndOwner=owner;
 pick.lpstrFile=name;pick.nMaxFile=MAX_PATH;pick.lpstrInitialDir=folder.c_str();
 pick.lpstrFilter=theme?L"Popify (*.poptheme)\0*.poptheme\0":L"Popify (*.popsettings)\0*.popsettings\0";
 pick.lpstrDefExt=theme?L"poptheme":L"popsettings";
 pick.Flags=OFN_EXPLORER|OFN_NOCHANGEDIR|OFN_PATHMUSTEXIST|(save?OFN_OVERWRITEPROMPT:OFN_FILEMUSTEXIST);
 if(!(save?GetSaveFileName(&pick):GetOpenFileName(&pick)))return {};
 if(_wcsicmp(fs::path(name).extension().c_str(),theme?L".poptheme":L".popsettings"))throw invalid_argument("type");
 return name;
}
void exportFile(Config c,PCWSTR name,bool theme){
 wstring file=name;
 auto temp=file+L".tmp-"+to_wstring(GetCurrentProcessId())+L"-"+to_wstring(GetTickCount64());
 HANDLE f=CreateFile(temp.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
 check_bool(f!=INVALID_HANDLE_VALUE);CloseHandle(f);
 try{
 config(c,true,temp,theme);
 check_bool(WritePrivateProfileString(L"Popify",L"Format",theme?L"1":L"2",temp.c_str()));
 check_bool(MoveFileEx(temp.c_str(),file.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH));}
 catch(...){DeleteFile(temp.c_str());throw;}
}
void loadFile(Config& c,wstring file,bool theme){
 if(GetPrivateProfileInt(L"Popify",L"Format",0,file.c_str())!=(theme?1u:2u))throw invalid_argument("format");
 if(GetPrivateProfileInt(L"Popify",L"Theme",444,file.c_str())>maxThemeId)throw invalid_argument("data");
 config(c,false,file,theme);
}
int statusLevel=-1,statusIssue=AudioMissing;
void statusText(HWND h){
 statusLevel=mixerLevel();
 statusIssue=mixerIssue;
 InvalidateRect(GetDlgItem(h,185),nullptr,FALSE);
}
void readInputs(HWND h,Config& c){
 for(int i=0;i<6;i++){c.alerts[i]=IsDlgButtonChecked(h,501+i);c.timesMs[i]=readNumber(h,i?510+i:105,1000);}
 c.durationMs=c.timesMs[0];c.step=GetDlgItemInt(h,107,nullptr,FALSE);
 c.start=IsDlgButtonChecked(h,108);c.popups=IsDlgButtonChecked(h,507);
 c.fadeMs=GetDlgItemInt(h,119,nullptr,FALSE);
 for(int i=0;i<7;i++)c.keys[i]=(int)SendDlgItemMessage(h,(i<4?110+i:156+i),HKM_GETHOTKEY,0,0);
}
