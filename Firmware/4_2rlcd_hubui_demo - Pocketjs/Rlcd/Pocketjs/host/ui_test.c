#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>
#undef assert
#define assert(expr) do { if(!(expr)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#expr); exit(1); } } while(0)
#include "../rlcd_demo.c"
#undef ST7305_DrawPixel
#undef ST7305_FillRect
extern volatile uint32_t pocket_heap_used,pocket_heap_peak;
static unsigned char pixels[300][400];
void ST7305_DrawPixel(uint16_t x,uint16_t y,uint8_t c) { assert(x<400 && y<300); pixels[y][x]=c?0:255; }
void ST7305_FillRect(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint8_t c) {
    unsigned i,j; for(j=y;j<y+h;j++) for(i=x;i<x+w;i++) ST7305_DrawPixel(i,j,c);
}
void ST7305_Clear(void) { memset(pixels,255,sizeof(pixels)); }
void ST7305_Flush(void) {}
static void save(int s,int p) {
    char path[80]; FILE *f; unsigned x,y; unsigned char rgb[3];
    sprintf(path,"host/scene%d-page%d.ppm",s,p); f=fopen(path,"wb"); assert(f);
    fprintf(f,"P6\n400 300\n255\n");
    for(y=0;y<300;y++) for(x=0;x<400;x++) { memset(rgb,pixels[y][x],3); fwrite(rgb,1,3,f); }
    fclose(f);
}
static void assert_blank(int x,int y,int w,int h) {
    int i,j; for(j=y;j<y+h;j++) for(i=x;i<x+w;i++) {
        if(pixels[j][i]!=255) fprintf(stderr,"Unexpected pixel at %d,%d\n",i,j);
        assert(pixels[j][i]==255);
    }
}
int main(void) {
    unsigned s,p,t,i; pocket_native_init(); RlcdDemo_Init();
    assert(glyph(0x6269)->advance==16); /* 扩: native Unifont cell. */
    assert(data_width("P1")==12 && data_width("U3")==12);
    assert(data_width("82.40")==30);
    assert(small_text(0,0,"MiB/s",rlcd_unit_glyphs,rlcd_unit_glyph_count,0)<=24);
    assert(boxes[1].x==12 && boxes[1].y==104 && boxes[1].w==88);
    assert(boxes[5].x==108 && boxes[5].y==200);
    assert(boxes[7].x==204 && boxes[7].y==104 && boxes[7].h==184);
    assert(text_width("信号 / 控制器")<=160);
    for(i=0;i<7;i++) {
        const char *labels[]={ports[i].type,ports[i].device,"未连接"};
        unsigned k;
        for(k=0;k<3;k++) {
            const char *str=labels[k];
            assert(text_width(str)<=76);
            while(*str) assert(glyph(codepoint(&str))!=NULL);
        }
    }
    for(s=0;s<3;s++) {
        RlcdDemo_SetScene((RlcdScene)s);
        for(p=0;p<2;p++) { RlcdDemo_SetPage((RlcdPage)p); save(s,p); }
        RlcdDemo_SetPage(RLCD_RATES); RlcdDemo_SetAutoCycle(0);
        if(s!=RLCD_ALL_CONNECTED) assert_blank(16,246,80,31); /* Exclude label descenders and border. */
        if(s==RLCD_DISCONNECTED) {
            assert_blank(16,150,80,31); assert_blank(112,150,80,31);
            assert_blank(112,246,80,31); assert_blank(304,150,80,31);
            assert_blank(304,246,80,31);
        }
        for(t=0;t<16;t++) {
            RlcdDemo_Tick1s();
            for(i=0;i<7;i++) {
                char str[16]; number(str,down[i]);
                assert(small_text(0,0,str,rlcd_rate_glyphs,rlcd_rate_glyph_count,0)<=44);
                if(!connected(i)) assert(down[i]==0 && up[i]==0);
                assert(down[i]<=base_down[i]*1025UL/1000);
            }
        }
    }
    assert(ports[0].icon==ICON_TYPE_C);
    { const char *s="CH637 Hub 状态台扩展C- -"; while(*s) assert(glyph(codepoint(&s))!=NULL); }
    RlcdDemo_Init(); for(t=0;t<6;t++) RlcdDemo_Tick1s(); assert(page==RLCD_SETTINGS);
    RlcdDemo_SetAnimation(0); t=phase; RlcdDemo_Tick1s(); assert(phase==t);
    RlcdDemo_SetPage((RlcdPage)99); assert(page==RLCD_SETTINGS);
    RlcdDemo_NextPage(); assert(page==RLCD_OVERVIEW);
    RlcdDemo_SetPage(RLCD_SETTINGS); RlcdDemo_SetPage(RLCD_OVERVIEW);
    { unsigned baseline=pocket_heap_used;
      for(t=0;t<1002;t++) { RlcdDemo_SetPage((RlcdPage)(t%2)); RlcdDemo_Tick1s(); }
      assert(pocket_heap_used==baseline);
      printf("Native layout: 1002 page switches; heap used=%u peak=%u (64-bit host)\n",pocket_heap_used,pocket_heap_peak);
    }
    puts("PASS: 6 page/scene renders, 48 animated frames, bounds, numeric widths, blank disconnected rate regions, fonts, two-page cycle and pause");
    return 0;
}
