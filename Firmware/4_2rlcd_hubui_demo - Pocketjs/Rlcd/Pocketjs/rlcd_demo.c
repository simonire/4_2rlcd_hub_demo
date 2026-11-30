/* CH637 UI prototype on CH585M: NO CH637/PD register access or EEPROM writes. */
#include "rlcd_demo.h"
#include "rlcd_font.h"
#include "st7305.h"
#include "pocket_ui.h"
#include <stddef.h>
#include <string.h>
#define BLACK ST7305_COLOR_BLACK
#define WHITE ST7305_COLOR_WHITE
static RlcdPage page;
static RlcdScene scene;
static PocketBox boxes[8];
/* Local paint coordinates are translated to each native layout box. */
static int origin_x,origin_y;
static void ui_pixel(int x,int y,uint8_t color) {
    x+=origin_x; y+=origin_y;
    if(x>=0 && x<400 && y>=0 && y<300) ST7305_DrawPixel(x,y,color);
}
static void ui_rect(int x,int y,int w,int h,uint8_t color) {
    int xx,yy;
    for(yy=0;yy<h;yy++) for(xx=0;xx<w;xx++) ui_pixel(x+xx,y+yy,color);
}
#define ST7305_DrawPixel ui_pixel
#define ST7305_FillRect ui_rect
static uint8_t seconds, phase, auto_cycle, animation;
static const uint16_t base_down[7] = {8240,3615,5420,2180,0,972,16};
static const uint16_t base_up[7]   = {1250,824,2110,132,0,680,4};
static const char *const protocol[7] = {"U3","U3","U3","U2","U2","U3","U2"};
typedef enum { ICON_TYPE_A, ICON_SD, ICON_TYPE_C, ICON_ETH, ICON_CHIP } PortIcon;
/* Board topology, NOT USB descriptor discovery. Replace generic device labels
 * only when an actual data source is available. Disconnected ports retain type. */
static const struct { const char *type; const char *device; PortIcon icon; } ports[7] = {
    {"Ext-C", "外接设备", ICON_TYPE_C},
    {"SD Card", "读卡器",   ICON_SD},
    {"Type-C", "外接设备", ICON_TYPE_C},
    {"USB-A", "外接设备", ICON_TYPE_A},
    {"USB-A", "外接设备", ICON_TYPE_A},
    {"ETH",   "网卡",     ICON_ETH},
    {"CH334", "内部设备", ICON_CHIP}
};
/* 16-point sine approximation, +/-25 per mille = +/-2.5%. */
static const int8_t wave[16] = {0,10,18,23,25,23,18,10,0,-10,-18,-23,-25,-23,-18,-10};
static uint32_t down[7], up[7];

static int connected(unsigned p)
{
    return scene != RLCD_DISCONNECTED && (scene == RLCD_ALL_CONNECTED || p != 4);
}
static void update_data(void)
{
    unsigned i;
    for(i=0;i<7;i++) {
        int factor = 1000 + wave[(phase+i*2)&15];
        down[i] = connected(i) ? (uint32_t)base_down[i]*factor/1000 : 0;
        up[i] = connected(i) ? (uint32_t)base_up[i]*factor/1000 : 0;
    }
}
static uint32_t codepoint(const char **s)
{
    const unsigned char *p=(const unsigned char *)*s;
    uint32_t cp=*p++;
    if(cp>=0xE0) { cp=((cp&15)<<12)|((p[0]&63)<<6)|(p[1]&63); p+=2; }
    else if(cp>=0xC0) { cp=((cp&31)<<6)|(p[0]&63); p++; }
    *s=(const char *)p;
    return cp;
}
static const RlcdGlyph *glyph(uint32_t cp)
{
    unsigned i;
    for(i=0;i<rlcd_glyph_count;i++) if(rlcd_glyphs[i].code==cp) return &rlcd_glyphs[i];
    return NULL;
}
static int text_width(const char *s)
{
    int n=0;
    while(*s) { const RlcdGlyph *g=glyph(codepoint(&s)); n+=g?g->advance:18; }
    return n;
}
static void text(int x,int y,const char *s,uint8_t color)
{
    while(*s) {
        const RlcdGlyph *g=glyph(codepoint(&s));
        if(g) {
            unsigned row,col;
            for(row=0;row<20;row++) for(col=0;col<24;col++)
                if(g->rows[row] & (1UL<<col)) ST7305_DrawPixel(x+col,y+row,color);
        }
        x+=g?g->advance:18;
    }
}
static void right(int edge,int y,const char *s,uint8_t c) { text(edge-text_width(s),y,s,c); }
static void center(int x,int y,int w,const char *s,uint8_t c) { text(x+(w-text_width(s))/2,y,s,c); }
/* Pixel-centre rounded rectangles, one-pixel outlines; no second framebuffer. */
static int inside(int x,int y,int w,int h,int r)
{
    int dx=x<r?r-1-x:(x>=w-r?x-(w-r):0);
    int dy=y<r?r-1-y:(y>=h-r?y-(h-r):0);
    return x>=0 && y>=0 && x<w && y<h && dx*dx+dy*dy<=r*r;
}
static void card(int x,int y,int w,int h,int r,int filled,int dashed)
{
    int i,j;
    for(j=0;j<h;j++) for(i=0;i<w;i++) {
        if(!inside(i,j,w,h,r)) continue;
        if(!filled && inside(i-1,j-1,w-2,h-2,r-1)) continue;
        if(dashed && ((i+j)/4)%2) continue;
        ST7305_DrawPixel(x+i,y+j,BLACK);
    }
}
static void number(char *out,uint32_t n)
{
    char rev[12]; unsigned len=0,i=0; uint32_t whole=n/100;
    do { rev[len++]=(char)('0'+whole%10); whole/=10; } while(whole);
    while(len) out[i++]=rev[--len];
    out[i++]='.'; out[i++]=(char)('0'+n/10%10); out[i++]=(char)('0'+n%10); out[i]=0;
}
/* Original 18x16 monochrome connector pictograms, no bitmap/image library. */
static void port_icon(int x,int y,PortIcon kind)
{
    unsigned i;
    if(kind==ICON_TYPE_A || kind==ICON_TYPE_C) {
        card(x,y+3,18,10,kind==ICON_TYPE_C?5:1,0,0);
        ST7305_FillRect(x+4,y+7,10,2,BLACK);
        if(kind==ICON_TYPE_A) {
            ST7305_FillRect(x+4,y+5,2,2,BLACK);
            ST7305_FillRect(x+12,y+5,2,2,BLACK);
        }
    } else if(kind==ICON_SD) {
        /* Clipped top-right corner and three exposed contacts. */
        ST7305_FillRect(x+3,y,9,1,BLACK);
        ST7305_FillRect(x+2,y+1,1,14,BLACK);
        ST7305_FillRect(x+3,y+15,12,1,BLACK);
        ST7305_FillRect(x+15,y+4,1,11,BLACK);
        for(i=0;i<4;i++) ST7305_DrawPixel(x+12+i,y+i,BLACK);
        for(i=0;i<3;i++) ST7305_FillRect(x+5+i*3,y+3,1,5,BLACK);
    } else if(kind==ICON_ETH) {
        card(x,y+1,18,13,1,0,0);
        for(i=0;i<4;i++) ST7305_FillRect(x+4+i*3,y+3,1,4,BLACK);
        ST7305_FillRect(x+5,y+10,8,1,BLACK);
        ST7305_FillRect(x+7,y+11,4,4,BLACK);
    } else {
        card(x+4,y+3,10,10,1,0,0);
        for(i=0;i<3;i++) {
            ST7305_FillRect(x+5+i*3,y,1,3,BLACK);
            ST7305_FillRect(x+5+i*3,y+13,1,3,BLACK);
            ST7305_FillRect(x+1,y+4+i*3,3,1,BLACK);
            ST7305_FillRect(x+14,y+4+i*3,3,1,BLACK);
        }
    }
}
/* Native 12px data and 8px units; generated rows preserve the BDF grid. */
static int font_text(int x,int y,const char *s,const RlcdGlyph *table,unsigned count,int draw,uint8_t color)
{
    int start=x;
    while(*s) {
        unsigned i,row,col; uint32_t cp=codepoint(&s);
        for(i=0;i<count;i++) if(table[i].code==cp) break;
        if(i==count) continue;
        if(draw) for(row=0;row<20;row++) for(col=0;col<24;col++)
            if(table[i].rows[row] & (1UL<<col)) ST7305_DrawPixel(x+col,y+row,color);
        x+=table[i].advance;
    }
    return x-start;
}
static int small_text(int x,int y,const char *s,const RlcdGlyph *t,unsigned n,int draw)
{ return font_text(x,y,s,t,n,draw,BLACK); }
static int data_width(const char *s)
{ return font_text(0,0,s,rlcd_rate_glyphs,rlcd_rate_glyph_count,0,BLACK); }
static void data_text(int x,int y,const char *s,uint8_t color)
{ font_text(x,y+2,s,rlcd_rate_glyphs,rlcd_rate_glyph_count,1,color); }
static void data_right(int edge,int y,const char *s,uint8_t color)
{ data_text(edge-data_width(s),y,s,color); }
static void data_center(int x,int y,int w,const char *s)
{ data_text(x+(w-data_width(s))/2,y,s,BLACK); }
static void summary_rate(int edge,int y,uint32_t value,int upload,int align_right)
{
    char number_str[16],s[24]; int width,x;
    number(number_str,value); strcpy(s,upload?"↑":"↓"); strcat(s,number_str);
    width=data_width(s);
    x=align_right?edge-width-3-small_text(0,0,"MiB/s",rlcd_unit_glyphs,rlcd_unit_glyph_count,0):edge;
    font_text(x,y,s,rlcd_rate_glyphs,rlcd_rate_glyph_count,1,WHITE);
    font_text(x+width+3,y+5,"MiB/s",rlcd_unit_glyphs,rlcd_unit_glyph_count,1,WHITE);
}
static void line(int x0,int y0,int x1,int y1)
{
    int dx=x1>x0?x1-x0:x0-x1, sx=x0<x1?1:-1;
    int dy=y1>y0?y0-y1:y1-y0, sy=y0<y1?1:-1, err=dx+dy;
    for(;;) {
        int e2;
        ST7305_DrawPixel(x0,y0,BLACK);
        if(x0==x1 && y0==y1) break;
        e2=2*err;
        if(e2>=dy) { err+=dy; x0+=sx; }
        if(e2<=dx) { err+=dx; y0+=sy; }
    }
}
static void compact_rate(int x,int y,uint32_t value,int upload)
{
    char s[16]; int width,tip=upload?y+2:y+12,tail=upload?y+12:y+2;
    number(s,value);
    width=small_text(0,0,s,rlcd_rate_glyphs,rlcd_rate_glyph_count,0);
    line(x+8,tail,x+8,tip);
    line(x+5,tip+(upload?3:-3),x+8,tip);
    line(x+11,tip+(upload?3:-3),x+8,tip);
    small_text(x+58-width,y,s,rlcd_rate_glyphs,rlcd_rate_glyph_count,1);
    small_text(x+61,y+6,"MiB/s",rlcd_unit_glyphs,rlcd_unit_glyph_count,1);
}
static void internal_devices(void)
{
    origin_x=boxes[7].x-204; origin_y=boxes[7].y-104;
    /* 8px inset: 14px outer radius - 8px = 6px inner radius.
     * Bottom outer-facing corners share centres; the top reserves a header. */
    card(204,104,boxes[7].w,boxes[7].h,14,0,!connected(6));
    data_text(211,109,"P7",BLACK); center(204,129,88,"CH334",BLACK);
    data_right(285,109,connected(6)?"U2":"- -",BLACK);
    card(212,152,72,60,6,0,!connected(6));
    card(212,220,72,60,6,0,!connected(6));
    /* 3.5mm headphone: symmetric crown, earpads and cable. */
    line(237,168,237,164); line(237,164,241,160);
    line(241,160,245,158); line(245,158,250,158);
    line(250,158,254,160); line(254,160,258,164); line(258,164,258,168);
    ST7305_FillRect(236,167,4,10,BLACK); ST7305_FillRect(256,167,4,10,BLACK);
    line(258,176,254,179); line(254,179,249,179);
    /* Generic USB trident for the second child. */
    line(248,246,248,227); line(248,227,244,231); line(248,227,252,231);
    line(248,241,240,236); line(240,236,240,231); card(237,226,5,5,2,1,0);
    line(248,239,256,234); line(256,234,256,230);
    ST7305_FillRect(254,226,5,5,BLACK); card(246,244,5,5,2,1,0);
    /* Child states are demonstration placeholders, not CH334 discovery. */
    data_center(212,185,72,connected(6)?"U2":"- -");
    data_center(212,253,72,connected(6)?"U2":"- -");
    origin_x=origin_y=0;
}
static void header(void)
{
    static const char *const titles[]={"CH637 Hub 状态台","设置"};
    int i,x=363;
    text(12,16,titles[page],BLACK);
    if(page==RLCD_OVERVIEW) {
        char s[]="0/7"; unsigned count=0;
        for(i=0;i<7;i++) count+=connected(i);
        s[0]=(char)('0'+count); data_right(350,16,s,BLACK);
    }
    for(i=0;i<2;i++) { int w=i==(int)page?15:5; card(x,23,w,5,2,1,0); x+=w+5; }
}
/* Shared identity row: port number, physical connector icon, USB category. */
static void port_heading(int x,int y,int w,unsigned p)
{
    char label[]="P1"; label[1]+=(char)p;
    data_text(x+7,y,label,BLACK);
    port_icon(x+(w-18)/2,y+1,ports[p].icon);
    data_right(x+w-7,y,connected(p)?protocol[p]:"- -",BLACK);
}
static void overview(void)
{
    static const uint8_t order[6]={0,2,1,4,3,5};
    unsigned i,n=0; uint32_t sum_down=0,sum_up=0;
    for(i=0;i<7;i++) { sum_down+=down[i]; sum_up+=up[i]; }
    origin_x=boxes[0].x-12; origin_y=boxes[0].y-48;
    card(12,48,boxes[0].w,boxes[0].h,10,1,0);
    text(24,53,"UP · Type-C",WHITE); data_right(376,53,"U3 · 5 Gbps",WHITE);
    /* Aggregate includes P7; hiding its card speeds does not remove traffic. */
    summary_rate(24,74,sum_down,0,0);
    summary_rate(376,74,sum_up,1,1);
    origin_x=origin_y=0;
    for(n=0;n<6;n++) {
        PocketBox b=boxes[n+1]; int x=b.x,y=b.y; i=order[n];
        card(x,y,b.w,b.h,10,0,!connected(i));
        port_heading(x,y+5,b.w,i);
        center(x,y+25,b.w,ports[i].type,BLACK);
        if(connected(i)) {
            compact_rate(x,y+45,down[i],0);
            compact_rate(x,y+65,up[i],1);
        }
    }
    internal_devices();
}
static void field(int x,int y,const char *name,const char *value)
{
    text(x+12,y,name,BLACK); right(x+172,y,value,BLACK);
}
static void settings(void)
{
    origin_x=boxes[0].x-12; origin_y=boxes[0].y-48;
    card(12,48,boxes[0].w,boxes[0].h,12,0,0);
    text(24,64,"DP Alt Mode",BLACK);
    ST7305_FillRect(24,94,160,1,BLACK);
    field(12,108,"协商状态","待接入"); field(12,144,"通道数量","—"); field(12,180,"引脚分配","—");
    origin_x=boxes[1].x-204; origin_y=boxes[1].y-48;
    card(204,48,boxes[1].w,boxes[1].h,12,0,0);
    text(216,64,"信号 / 控制器",BLACK); ST7305_FillRect(216,94,160,1,BLACK);
    field(204,108,"HPD","—"); field(204,144,"IRQ","—"); field(204,180,"控制器","未配置");
    origin_x=boxes[2].x-12; origin_y=boxes[2].y-236;
    card(12,236,boxes[2].w,boxes[2].h,12,0,0); text(24,248,"功能预留",BLACK); right(376,248,"只读",BLACK);
    origin_x=origin_y=0;
}
void RlcdDemo_Render(void)
{
    pocket_native_layout((uint32_t)page,boxes);
    ST7305_Clear(); header();
    if(page==RLCD_OVERVIEW) overview(); else settings();
    ST7305_Flush();
}
void RlcdDemo_Init(void)
{
    page=RLCD_OVERVIEW; scene=RLCD_TYPICAL; seconds=phase=0; auto_cycle=animation=1;
    update_data(); RlcdDemo_Render();
}
void RlcdDemo_SetPage(RlcdPage p)
{
    if((unsigned)p>RLCD_SETTINGS) return;
    page=p; seconds=0; RlcdDemo_Render();
}
void RlcdDemo_NextPage(void) { RlcdDemo_SetPage((RlcdPage)((page+1)%2)); }
void RlcdDemo_SetScene(RlcdScene s)
{
    if((unsigned)s>RLCD_DISCONNECTED) return;
    scene=s; update_data(); RlcdDemo_Render();
}
void RlcdDemo_SetAutoCycle(uint8_t enabled) { auto_cycle=!!enabled; seconds=0; }
void RlcdDemo_SetAnimation(uint8_t enabled) { animation=!!enabled; }
void RlcdDemo_Tick1s(void)
{
    if(animation) { phase=(phase+1)&15; update_data(); }
    if(auto_cycle && ++seconds>=6) { RlcdDemo_NextPage(); return; }
    if(page==RLCD_OVERVIEW && animation) RlcdDemo_Render();
}
