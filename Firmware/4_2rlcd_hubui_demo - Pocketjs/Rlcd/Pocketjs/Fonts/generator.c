/* Generate fixed-size 1-bit C subsets from licensed BDF inputs; no resampling. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
typedef struct { int advance,w,h,x,y; uint32_t rows[32]; } BitmapGlyph;
typedef struct { int ascent; BitmapGlyph *glyph[65536]; } BitmapFont;
static uint32_t codepoint(const char **s) {
    const unsigned char *p=(const unsigned char *)*s;uint32_t cp=*p++;
    if(cp>=0xe0) {cp=((cp&15)<<12)|((p[0]&63)<<6)|(p[1]&63);p+=2;}
    else if(cp>=0xc0) {cp=((cp&31)<<6)|(p[0]&63);p++;}
    *s=(const char *)p;return cp;
}
static BitmapFont *load_bdf(const char *path) {
    FILE *f=fopen(path,"rb");if(!f) {perror(path);exit(1);}
    BitmapFont *font=calloc(1,sizeof(*font));char line[512];BitmapGlyph g={0};int cp=-1,row=-1;
    while(fgets(line,sizeof(line),f)) {
        if(!strncmp(line,"FONT_ASCENT ",12)) font->ascent=atoi(line+12);
        else if(!strncmp(line,"STARTCHAR ",10)) {memset(&g,0,sizeof(g));cp=-1;row=-1;}
        else if(!strncmp(line,"ENCODING ",9)) cp=atoi(line+9);
        else if(!strncmp(line,"DWIDTH ",7)) g.advance=atoi(line+7);
        else if(!strncmp(line,"BBX ",4)) sscanf(line+4,"%d %d %d %d",&g.w,&g.h,&g.x,&g.y);
        else if(!strncmp(line,"BITMAP",6)) row=0;
        else if(!strncmp(line,"ENDCHAR",7)) {
            if(cp>=0&&cp<65536&&g.w<=32&&g.h<=32) {font->glyph[cp]=malloc(sizeof(g));*font->glyph[cp]=g;}
            row=-1;
        } else if(row>=0&&row<g.h&&row<32) g.rows[row++]=(uint32_t)strtoul(line,0,16);
    }
    fclose(f);return font;
}
static void emit(FILE *out,BitmapFont *font,const char *name,const char *chars,int offset) {
    unsigned char selected[65536]={0};
    while(*chars) {uint32_t cp=codepoint(&chars);if(cp<65536) selected[cp]=1;}
    fprintf(out,"const RlcdGlyph rlcd_%sglyphs[] = {\n",name);
    for(unsigned cp=0;cp<65536;cp++) if(selected[cp]) {
        BitmapGlyph *g=font->glyph[cp];uint32_t rows[20]={0};
        if(!g) {fprintf(stderr,"Missing U+%04X\n",cp);exit(1);}
        for(int r=0;r<g->h;r++) for(int c=0;c<g->w;c++) if(g->rows[r] & (1u<<(((g->w+7)/8)*8-1-c))) {
            int x=g->x+c,y=offset+font->ascent-g->h-g->y+r;
            if(x<0||x>=24||y<0||y>=20) {fprintf(stderr,"Clipped U+%04X\n",cp);exit(1);}
            rows[y]|=1u<<x;
        }
        fprintf(out,"{0x%04XU,%d,{",cp,g->advance);
        for(int r=0;r<20;r++) fprintf(out,"0x%06XU%s",rows[r],r==19?"":",");
        fprintf(out,"}},\n");
    }
    fprintf(out,"};\nconst unsigned rlcd_%sglyph_count=sizeof(rlcd_%sglyphs)/sizeof(rlcd_%sglyphs[0]);\n",name,name,name);
}
int main(int argc,char **argv) {
    if(argc!=5) return 1;
    BitmapFont *a=load_bdf(argv[1]),*b=load_bdf(argv[2]),*c=load_bdf(argv[3]);
    FILE *f=fopen(argv[4],"wb");if(!f) return 1;
    fputs("/* Generated native 16/12/8px subsets. No scaling. See Fonts/LICENSES. */\n#include \"rlcd_font.h\"\n",f);
    emit(f,a,""," 总览速率设置链路端口合计下传上传无已连接行协商状态待入通道数量引脚分配信号控制器未功能预留只读外设备卡网板载内部扩展台—·↓↑/.-0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz",2);
    emit(f,b,"rate_"," -./·↓↑0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz",2);
    emit(f,c,"unit_","MiB/s",0);
    fclose(f);return 0;
}
