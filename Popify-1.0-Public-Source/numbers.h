// Store time as integer milliseconds and stroke width as hundredths of a pixel.
// Files remain human-readable and accept earlier whole-second and whole-pixel values.
int scaledNumber(PCWSTR text,int scale){
 int value=0,place=scale;bool sep=false,digit=false;
 for(;*text;++text){
 if((*text==L'.'||*text==L',')&&!sep){sep=true;continue;}
 if(*text<L'0'||*text>L'9')return -1;
 digit=true;int d=*text-L'0';
 if(!sep){if(value>1000*scale)return -1;value=value*10+d*scale;}
 else{place/=10;if(!place)return -1;value+=place*d;}
 }
 return digit&&(!sep||place!=scale)?value:-1;
}
wstring formatNumber(int value,int scale,bool english=true){
 wstring s=to_wstring(value/scale);
 if(value%scale){
 s+=english?L'.':L',';
 s+=to_wstring(scale+value%scale).substr(1);
 while(s.back()==L'0')s.pop_back();}
 return s;
}
int readNumber(HWND h,int id,int scale){
 wchar_t buf[32]{};
 if(GetWindowTextLength(GetDlgItem(h,id))>=int(size(buf)))return -1;
 GetDlgItemText(h,id,buf,int(size(buf)));return scaledNumber(buf,scale);
}
void setNumber(HWND h,int id,int value,int scale,bool english){
 SetDlgItemText(h,id,formatNumber(value,scale,english).c_str());
}
constexpr int noBorder=4;
constexpr int defaultStroke=150;
constexpr int minDuration=100,maxDuration=20000;
