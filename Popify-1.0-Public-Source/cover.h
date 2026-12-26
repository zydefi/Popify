#include <winrt/Windows.Storage.Streams.h>


using Cover=shared_ptr<g::Bitmap>;
Cover decodeCover(IStream* stream){
 g::Bitmap source(stream);
 int w=source.GetWidth(),h=source.GetHeight();
 if(w<=0||h<=0||w>8192||h>8192)return {};
 int side=min(w,h),target=min(512,side);
 auto copy=make_shared<g::Bitmap>(target,target,PixelFormat32bppPARGB);
 g::Graphics dc(copy.get());dc.SetInterpolationMode(g::InterpolationModeHighQualityBicubic);
 if(dc.DrawImage(&source,g::Rect(0,0,target,target),(w-side)/2,(h-side)/2,side,side,g::UnitPixel)!=g::Ok)return {};
 return copy;
}
Cover readCover(GlobalSystemMediaTransportControlsSessionMediaProperties const& props){
 static wstring key;
 static Cover cached;
 try{
 wstring next=wstring(props.Title())+L"\n"+props.Artist().c_str()+L"\n"+props.AlbumTitle().c_str();
 if(key==next&&cached)return cached;
 key=next;cached.reset();
 auto thumb=props.Thumbnail();if(!thumb)return {};
 auto input=thumb.OpenReadAsync().get();
 if(!input||!input.Size()||input.Size()>16*1024*1024)return {};
 com_ptr<IStream> stream;
 Windows::Storage::Streams::DataReader reader(input);
 unsigned count=unsigned(input.Size());
 if(reader.LoadAsync(count).get()!=count)return {};
 vector<uint8_t> bytes(count);reader.ReadBytes(bytes);
 stream.attach(SHCreateMemStream(bytes.data(),count));if(!stream)return {};
 cached=decodeCover(stream.get());
 return cached;
 }catch(...){return {};}
}
