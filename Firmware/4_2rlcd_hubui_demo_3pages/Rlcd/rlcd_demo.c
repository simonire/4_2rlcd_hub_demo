/* CH637 UI prototype on CH585M: NO CH637/PD register access or EEPROM writes. */
#include "rlcd_demo.h"
#include "rlcd_font.h"
#include "st7305.h"
#include <stddef.h>
#define BLACK ST7305_COLOR_BLACK
#define WHITE ST7305_COLOR_WHITE
static RlcdPage page;
static RlcdScene scene;
static uint8_t seconds, phase, auto_cycle, animation;
static const uint16_t base_down[7] = {8240,3615,5420,2180,0,972,16};
static const uint16_t base_up[7]   = {1250,824,2110,132,0,680,4};
static const char *const protocol[7] = {"U3","U3","U3","U2","U2","U3","U2"};
typedef enum { ICON_TYPE_A, ICON_SD, ICON_TYPE_C, ICON_ETH, ICON_CHIP } PortIcon;
/* Board topology, NOT USB descriptor discovery. Replace generic device labels
 * only when an actual data source is available. Disconnected ports retain type. */
static const struct { const char *type; const char *device; PortIcon icon; } ports[7] = {
    {"Type-A", "外接设备", ICON_TYPE_A},
    {"SD",     "读卡器",   ICON_SD},
    {"Type-C", "外接设备", ICON_TYPE_C},
    {"Type-A", "外接设备", ICON_TYPE_A},
    {"Type-A", "外接设备", ICON_TYPE_A},
    {"RJ45",   "网卡",     ICON_ETH},
    {"板载",   "内部设备", ICON_CHIP}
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
static void rate(int x,int y,int w,uint32_t n,int upload,uint8_t color,int align_right)
{
    char s[16]; int width;
    number(s,n); width=text_width(s)+text_width("↑")+3;
    if(align_right) x+=w-width;
    else x+=(w-width)/2;
    text(x,y,upload?"↑":"↓",color);
    text(x+text_width("↑")+3,y,s,color);
}
static void header(void)
{
    static const char *const titles[]={"总览","速率","设置"};
    int i,x=353;
    text(12,16,titles[page],BLACK);
    if(page==RLCD_OVERVIEW) {
        char s[]="0/7"; unsigned count=0;
        for(i=0;i<7;i++) count+=connected(i);
        s[0]=(char)('0'+count); right(341,16,s,BLACK);
    }
    for(i=0;i<3;i++) { int w=i==(int)page?15:5; card(x,23,w,5,2,1,0); x+=w+5; }
}
/* Shared identity row: port number, physical connector icon, USB category. */
static void port_heading(int x,int y,int w,unsigned p)
{
    char label[]="P1"; label[1]+=(char)p;
    text(x+7,y,label,BLACK);
    port_icon(x+(w-18)/2,y+1,ports[p].icon);
    right(x+w-7,y,connected(p)?protocol[p]:"—",BLACK);
}
static void overview(void)
{
    unsigned i;
    card(12,48,376,68,12,1,0);
    text(24,60,"UP · Type-C",WHITE); right(376,60,"U3",WHITE);
    text(24,86,"链路速率",WHITE); right(376,86,"5 Gbps",WHITE);
    for(i=0;i<7;i++) {
        int x=12+(i%4)*96,y=124+(i/4)*86;
        card(x,y,88,78,12,0,!connected(i));
        port_heading(x,y+7,88,i);
        center(x,y+30,88,ports[i].type,BLACK);
        center(x,y+54,88,connected(i)?ports[i].device:"未连接",BLACK);
    }
}
static void rates(void)
{
    unsigned i,n=0; uint32_t sum_down=0,sum_up=0;
    for(i=0;i<7;i++) { sum_down+=down[i]; sum_up+=up[i]; }
    card(12,48,376,68,12,1,0);
    text(24,60,"UP · 端口合计",WHITE);
    rate(24,86,160,sum_down,0,WHITE,0); rate(216,86,160,sum_up,1,WHITE,1);
    text(12,128,"MiB/s",BLACK); right(388,128,"↓ 下传 / ↑ 上传",BLACK);
    for(i=0;i<7;i++) if(connected(i)) {
        int x=12+(n%4)*96-(n%4)/2,y=156+(n/4)*69;
        int w=(n%2)?89:90;
        card(x,y,w,63,8,0,0);
        port_heading(x,y+4,w,i);
        rate(x,y+22,w,down[i],0,BLACK,0);
        rate(x,y+40,w,up[i],1,BLACK,0);
        n++;
    }
    if(!n) center(12,197,376,"无已连接下行端口",BLACK);
}
static void field(int x,int y,const char *name,const char *value)
{
    text(x+12,y,name,BLACK); right(x+172,y,value,BLACK);
}
static void settings(void)
{
    card(12,48,184,180,12,0,0); card(204,48,184,180,12,0,0);
    text(24,64,"DP Alt Mode",BLACK); text(216,64,"信号 / 控制器",BLACK);
    ST7305_FillRect(24,94,160,1,BLACK); ST7305_FillRect(216,94,160,1,BLACK);
    field(12,108,"协商状态","待接入"); field(12,144,"通道数量","—"); field(12,180,"引脚分配","—");
    field(204,108,"HPD","—"); field(204,144,"IRQ","—"); field(204,180,"控制器","未配置");
    card(12,236,376,42,12,0,0); text(24,248,"功能预留",BLACK); right(376,248,"只读",BLACK);
}
void RlcdDemo_Render(void)
{
    ST7305_Clear(); header();
    if(page==RLCD_OVERVIEW) overview(); else if(page==RLCD_RATES) rates(); else settings();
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
void RlcdDemo_NextPage(void) { RlcdDemo_SetPage((RlcdPage)((page+1)%3)); }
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
    if(page==RLCD_RATES && animation) RlcdDemo_Render();
}
