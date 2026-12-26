struct Theme{PCWSTR name;DWORD start,end,accent;bool light=false;};
constexpr Theme themes[]={
 {L"Forest",0x182b28,0x0d1016,0x76efbc},
 {L"Mint",0xe6f8ee,0xffffff,0x00684b,true},
 {L"Amethyst",0x392951,0x161421,0xd5abff},
 {L"Ocean",0x133c50,0x0b1927,0x56e5ff},
 {L"Custom RGB",0,0,0},
 {L"Sunset",0x57242d,0x211624,0xffb281},
 {L"Northern Lights",0x094743,0x302354,0x6effd6},
 {L"Cherry",0x611534,0x230f1b,0xff94b8},
 {L"Cobalt",0x193b88,0x090f2d,0x90d9ff},
 {L"Amber",0x503619,0x1d1413,0xffd469},
 {L"Graphite",0x31343b,0x090a0d,0xe2e6ee},
 {L"Wasabi",0x233d1e,0x10180c,0xc0fc59},
 {L"Orchid",0x55185d,0x211342,0xff9bf4},
 {L"Glacier",0xd0eaff,0xf5fbff,0x03569d,true},
 {L"Peach",0xffd5bc,0xfff8ec,0x973916,true},
 {L"Lilac",0xddd4ff,0xffeff8,0x693597,true},
 {L"Vanilla",0xffedb5,0xfffbec,0x795006,true},
 {L"Rose",0xfacbdf,0xfff5f5,0xa21c52,true},
 {L"Espresso",0x422a22,0x150f0b,0xeebc98},
 {L"Lava",0x681b10,0x1c0c18,0xff9971},
 {L"Neon",0x16205d,0x4e1347,0x72efff},
 {L"Teal",0x00515a,0x062831,0x5bffd7},
 {L"Saffron",0x653d02,0x372018,0xffdb4d},
 {L"Blueberry",0x423782,0x121e41,0xa9c5ff},
 {L"Watermelon",0x702d46,0x33172b,0x65efb0},
 {L"Pistachio",0xc7f3b1,0xf5ffd9,0x23611b,true},
 {L"Coral",0xffa995,0xffe6c6,0x822234,true},
 {L"Ice Mint",0xaff6e6,0xc5eaff,0x005272,true},
 {L"Sand",0xe8cda7,0xfff9df,0x794329,true},
 {L"Copper",0x603422,0x19262c,0xffba83},
 {L"Supernova",0x16385c,0x691550,0xffcd48},
 {L"Moss",0x39491c,0x182118,0xf4dd81},
 {L"Raspberry",0x7d1047,0x390928,0xffc7e6},
 {L"Rainbow",0xffc4e7,0xa6e8ff,0x5c2a8b,true},
 {L"Pearl",0xfefefa,0xd1d7df,0x404c62,true},
 {L"Charcoal",0x171719,0x010102,0xff6457},
 {L"Night Sky",0x06102a,0x152f52,0xffedb5},
 {L"Studio",0x353639,0x171719,0xffb429},
 {L"Cassette",0xfff0ce,0xe5d6b8,0xbd4109,true},
 {L"Paper",0xf8f2de,0xfffcef,0x922535,true},
 {L"Radar",0x0b1c29,0x02070c,0x82e6ff},
 {L"Phosphor",0x102e19,0x020904,0x79ff8f},
 {L"Inkstone",0x1d2126,0x302339,0xe7d0aa},
 {L"Polaroid",0xf3ece0,0xe6e5df,0x126193,true},
 {L"Sapphire",0x123968,0x070b28,0x86bbff},
 {L"Marmalade",0xffe786,0xffb071,0x872d11,true},
 {L"Platinum",0xcbcdd3,0xfcffff,0x393e68,true},
 {L"Disco",0x4b116a,0x171551,0xff8fc6},
 {L"Embers",0x211810,0x601b18,0xffcb5e},
 {L"Waves",0x02414c,0x052042,0x71e8cf},
 {L"Plum",0x341e41,0x200f25,0xe4aad5},
 {L"Forest Blue",0x182439,0x0d1016,0x80baff},
 {L"Forest Red",0x331c23,0x0d1016,0xff858b},
 {L"Forest Violet",0x2a2039,0x0d1016,0xc0a1ff},
 {L"Forest Gold",0x30291c,0x0d1016,0xf5cd79}
};
DWORD themeEdge(Config const& c){
 const auto& t=themes[c.theme];
 DWORD tone=c.theme==4?DWORD(c.rgb[2]):t.accent;
 return tone|(t.light?0x65000000u:0x72000000u);
}
constexpr PCWSTR directions[]={finnish::downRight,finnish::right,finnish::left,finnish::down,finnish::up,finnish::upRight,finnish::downLeft,finnish::upLeft,finnish::solidColor};
constexpr PCWSTR effects[]={finnish::noAnimation,finnish::fade,finnish::fromBottom,finnish::fromTop,finnish::fromLeft,finnish::fromRight,finnish::bounce,finnish::arc,finnish::swing};
void background(g::Graphics& b,Config const& c,float w,float h,float radius){
 auto t=themes[c.theme];
 DWORD first=0xff000000u|(c.theme==4?c.rgb[0]:t.start);
 DWORD lastColor=0xff000000u|(c.theme==4?c.rgb[1]:t.end);
 if(c.direction==8||first==lastColor){g::SolidBrush fill(first);roundBox(b,fill,0,0,w,h,radius);return;}
 const float dx[]={1,1,-1,0,0,1,-1,-1},dy[]={1,0,0,1,-1,-1,1,-1};
 float x=dx[c.direction],y=dy[c.direction];
 float extent=(abs(x)*w+abs(y)*h+2)/(2*(x*x+y*y));
 g::LinearGradientBrush brush(g::PointF(w/2-x*extent,h/2-y*extent),g::PointF(w/2+x*extent,h/2+y*extent),first,lastColor);
 roundBox(b,brush,0,0,w,h,radius);
}

// Keep saved theme IDs independent of the order in the menu.
constexpr int themeOrder[]={
 0,51,52,53,54, // Forest variants
 10,35,18,42,3,44,21,2,50,5,7,9,29,11,31, // subdued dark colors
 34,46,1,13,27,25,15,17,14,16,28,26,45, // light colors
 8,49,23,12,32,19,48,22,36,24,6,20,30,47,33, // bold gradients
 39,43,37,38,40,41,4 // stylized cards and custom colors
};
constexpr int themeId(int row){return row>=0&&row<int(size(themeOrder))?themeOrder[row]:0;}
constexpr int themeRow(int id){
 for(int i=0;i<int(size(themeOrder));i++)if(themeOrder[i]==id)return i;
 return 0;
}
static_assert(size(themeOrder)==size(themes)&&size(themes)==maxThemeId+1);
static_assert([]{for(int i=0;i<=maxThemeId;i++)if(themeId(themeRow(i))!=i)return false;return true;}());
