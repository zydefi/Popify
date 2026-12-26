struct Caption{int id;PCWSTR text;};
const Caption captions[]={
 {501,L"Track changes"},{502,L"Playback resumes"},{503,L"Paused"},{504,L"Volume changes"},{505,L"Spotify connects"},{506,L"10 seconds left"},{403,L"Duration (0.1–20 seconds)"},{131,L"SETTINGS"},{150,L"Position & motion"},{151,L"Appearance"},{152,L"Notifications"},{153,L"Hotkeys"},{507,L"Enable popup notifications"},{155,L"Application"},{175,L"Find"},{126,L"Custom RGB…"},{121,L"Reset defaults"},{IDCANCEL,L"Cancel"},{IDOK,L"Save"},
 {400,L"Display"},{401,L"Position"},{402,L"Event"},{116,L"Keep the popup visible"},{125,L"Hide when there is no track"},{108,L"Launch at Windows sign-in"},{404,L"Drag the popup to position it. Drag a corner to resize it."},
 {405,L"Theme"},{406,L"Gradient"},{407,L"Size"},{408,L"Opacity"},{124,L"Artwork"},{106,L"Artist"},{109,L"Progress bar"},{122,L"Edit elements, size and border"},
 {409,L"Animation"},{410,L"Fade time (ms)"},{120,L"Preview"},{412,L"Long titles"},{123,L"Preview current title"},{413,L"Choose a scrolling style to preview it above."},
 {414,L"Next track"},{415,L"Play / pause"},{416,L"Volume up"},{417,L"Volume down"},{418,L"Previous track"},{419,L"Show track"},{420,L"Copy artist and title"},{421,L"Volume step (%)"},{423,L"Press a key or combination. Right-click to clear."},
 {430,L"Layout"},{431,L"Corners"},{177,L"Save as…"},{178,L"Load…"},{432,L"Saved themes"},{433,L"Themes include colors, layout, size and opacity. Share a theme by sending its file."},
 {434,L"Language"},{181,L"Dark settings window"},{182,L"Export settings…"},{183,L"Import settings…"},{435,L"Connection status"}
};
void translate(HWND h,bool english){
 static int active=-1;
 if(active==int(english)&&GetProp(h,L"Translated"))return;
 SetProp(h,L"Translated",(HANDLE)1);active=english;
 themePrompt(h,english);
 SendDlgItemMessage(h,174,EM_SETCUEBANNER,0,(LPARAM)(english?L"Search":finnish::search));
 if(english){for(auto& c:captions)SetDlgItemText(h,c.id,c.text);}
 else finnish::apply(h,finnish::mainDialog);
 auto options=[&](int id,initializer_list<PCWSTR> items){
 int sel=(int)SendDlgItemMessage(h,id,CB_GETCURSEL,0,0);
 SendDlgItemMessage(h,id,CB_RESETCONTENT,0,0);
 for(auto item:items)SendDlgItemMessage(h,id,CB_ADDSTRING,0,(LPARAM)item);
 SendDlgItemMessage(h,id,CB_SETCURSEL,sel,0);};
 if(english){
 options(102,{L"Bottom right",L"Bottom left",L"Top right",L"Top left",L"Custom"});
 options(104,{L"Small",L"Medium",L"Large",L"Custom"});
 options(114,{L"Shrink and scroll",L"Shrink only",L"Scroll only"});
 options(117,{L"None",L"Fade",L"From bottom",L"From top",L"From left",L"From right",L"Bounce",L"Arc",L"Swing"});
 options(118,{L"↘ Down right",L"→ Right",L"← Left",L"↓ Down",L"↑ Up",L"↗ Up right",L"↙ Down left",L"↖ Up left",L"Solid"});
 options(170,{L"Classic",L"Minimal",L"Pill",L"Compact",L"Album",L"Island",L"Vinyl",L"Sidebar"});
 }else{
 options(102,{finnish::bottomRight,finnish::bottomLeft,finnish::topRight,finnish::topLeft,finnish::customPosition});
 options(104,{finnish::smallSize,finnish::medium,finnish::large,finnish::customSize});
 options(114,{finnish::shrinkScroll,finnish::shrinkOnly,finnish::scrollOnly});
 for(int id:{117,118,170}){
 int sel=(int)SendDlgItemMessage(h,id,CB_GETCURSEL,0,0);SendDlgItemMessage(h,id,CB_RESETCONTENT,0,0);
 auto items=id==117?effects:id==118?directions:shapes;
 for(int k=0;k<(id==170?8:9);k++)SendDlgItemMessage(h,id,CB_ADDSTRING,0,(LPARAM)items[k]);
 SendDlgItemMessage(h,id,CB_SETCURSEL,sel,0);}
 }
 int screen=(int)SendDlgItemMessage(h,101,CB_GETCURSEL,0,0);
 SendDlgItemMessage(h,101,CB_RESETCONTENT,0,0);
 SendDlgItemMessage(h,101,CB_ADDSTRING,0,(LPARAM)(english?L"All displays":finnish::allDisplays));
 int i=0;for(auto& d:displays()){
 auto name=(english?L"Display ":finnish::display)+to_wstring(++i)+(d.main?(english?L" (primary)":finnish::primary):L"");
 SendDlgItemMessage(h,101,CB_ADDSTRING,0,(LPARAM)name.c_str());}
 SendDlgItemMessage(h,101,CB_SETCURSEL,screen,0);
}
void findOption(HWND h){
 wchar_t query[100]{};GetDlgItemText(h,174,query,100);if(!*query)return;
 auto clear=[&](){SetDlgItemText(h,174,L"");};
 for(int i=0;i<6;i++){
 for(auto id:groups[i]){
 wchar_t text[320]{};GetDlgItemText(h,id,text,320);
 if(StrStrIW(text,query)){
 clear();selectPage(h,i);
 HWND field=GetDlgItem(h,id);
 if(!(GetWindowLongPtr(field,GWL_STYLE)&WS_TABSTOP))field=GetNextDlgTabItem(h,field,FALSE);
 SetFocus(field);return;}}
 wchar_t title[64];GetDlgItemText(h,150+i,title,64);
 if(StrStrIW(title,query)){clear();selectPage(h,i);return;}}
 MessageBox(h,draft.english?L"No matching setting.":finnish::noMatchingSetting,L"Popify",MB_OK);
}
