// The compositor needs premultiplied BGRA pixels. Keep one DIB only while a
// popup is visible so opacity changes can reuse the rendered frame.
struct PopupFrame{
 HDC dc=nullptr;
 HBITMAP image=nullptr;
 HGDIOBJ originalBitmap=nullptr;
 BYTE* pixels=nullptr;
 int width=0,height=0;
 BYTE alpha=255;
 PopupFrame()=default;
 PopupFrame(PopupFrame const&)=delete;
 PopupFrame& operator=(PopupFrame const&)=delete;
 ~PopupFrame(){release();}
 void release(){
 if(originalBitmap)SelectObject(dc,originalBitmap);
 if(image)DeleteObject(image);
 if(dc)DeleteDC(dc);
 dc=nullptr;image=nullptr;originalBitmap=nullptr;pixels=nullptr;
 }
 bool resize(int w,int h){
 if(w<=0||h<=0)return false;
 if(image&&width==w&&height==h)return true;
 release();
 BITMAPINFO info{};auto& hdr=info.bmiHeader;
 hdr.biSize=sizeof hdr;hdr.biWidth=w;hdr.biHeight=-h;
 hdr.biPlanes=1;hdr.biBitCount=32;hdr.biCompression=BI_RGB;
 dc=CreateCompatibleDC(nullptr);
 if(!dc)return false;
 void* data=nullptr;
 image=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&data,nullptr,0);
 if(!image){release();return false;}
 originalBitmap=SelectObject(dc,image);pixels=(BYTE*)data;width=w;height=h;
 return true;
 }
 bool present(HWND h)const{
 if(!image)return false;
 SIZE extent{width,height};POINT origin{};
 BLENDFUNCTION blend{AC_SRC_OVER,0,alpha,AC_SRC_ALPHA};
 return UpdateLayeredWindow(h,nullptr,nullptr,&extent,dc,&origin,0,&blend,ULW_ALPHA)!=FALSE;
 }
 // Clip the entire card, including freely positioned artwork, with a
 // one-pixel coverage ramp at the rounded edge. Only visit corner pixels.
 void corners(float r){
 if(r<=0)return;
 int limit=min(int(ceil(r)),min(width,height)/2);
 for(int y=0;y<limit;y++)for(int x=0;x<limit;x++){
 float dx=r-x-.5f,dy=r-y-.5f,d2=dx*dx+dy*dy;
 if(d2<=(r-.5f)*(r-.5f))break;
 unsigned coverage=unsigned(255*clamp(r+.5f-sqrtf(d2),0.f,1.f)+.5f);
 for(int row:{y,height-1-y})for(int col:{x,width-1-x}){
 BYTE* p=pixels+4*(row*width+col);
 for(int i=0;i<4;i++)p[i]=BYTE((p[i]*coverage+127)/255);}
 }}
};
