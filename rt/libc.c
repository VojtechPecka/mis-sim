/* Minimální standardní knihovna C pro simulátor desky MIS (WebAssembly) */
#include <stddef.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <assert.h>
#include <time.h>
#include <math.h>
#define IMP(n) __attribute__((import_module("env"),import_name(n)))
IMP("hw_in") int hw_in(int id);
IMP("hw_msg") int hw_msg(int kind, const void *a, const void *b);
int errno;
/* ---------- string.h ---------- */
__attribute__((weak)) void *memcpy(void *d,const void *s,size_t n){unsigned char *a=d;const unsigned char *b=s;while(n--)*a++=*b++;return d;}
__attribute__((weak)) void *memmove(void *d,const void *s,size_t n){unsigned char *a=d;const unsigned char *b=s;if(a<b){while(n--)*a++=*b++;}else{a+=n;b+=n;while(n--)*--a=*--b;}return d;}
__attribute__((weak)) void *memset(void *d,int c,size_t n){unsigned char *a=d;while(n--)*a++=(unsigned char)c;return d;}
__attribute__((weak)) int memcmp(const void *x,const void *y,size_t n){const unsigned char *a=x,*b=y;while(n--){if(*a!=*b)return *a-*b;a++;b++;}return 0;}
__attribute__((weak)) void *memchr(const void *s,int c,size_t n){const unsigned char *p=s;while(n--){if(*p==(unsigned char)c)return (void*)p;p++;}return 0;}
__attribute__((weak)) size_t strlen(const char *s){size_t n=0;while(s[n])n++;return n;}
__attribute__((weak)) char *strcpy(char *d,const char *s){char *r=d;while((*d++=*s++));return r;}
__attribute__((weak)) char *strncpy(char *d,const char *s,size_t n){size_t i=0;for(;i<n&&s[i];i++)d[i]=s[i];for(;i<n;i++)d[i]=0;return d;}
__attribute__((weak)) char *strcat(char *d,const char *s){char *r=d;while(*d)d++;while((*d++=*s++));return r;}
__attribute__((weak)) char *strncat(char *d,const char *s,size_t n){char *r=d;while(*d)d++;while(n--&&*s)*d++=*s++;*d=0;return r;}
__attribute__((weak)) int strcmp(const char *a,const char *b){while(*a&&*a==*b){a++;b++;}return (unsigned char)*a-(unsigned char)*b;}
__attribute__((weak)) int strncmp(const char *a,const char *b,size_t n){while(n&&*a&&*a==*b){a++;b++;n--;}return n?(unsigned char)*a-(unsigned char)*b:0;}
__attribute__((weak)) char *strchr(const char *s,int c){for(;;s++){if(*s==(char)c)return (char*)s;if(!*s)return 0;}}
__attribute__((weak)) char *strrchr(const char *s,int c){const char *r=0;for(;;s++){if(*s==(char)c)r=s;if(!*s)return (char*)r;}}
__attribute__((weak)) char *strstr(const char *h,const char *n){size_t l=strlen(n);if(!l)return (char*)h;for(;*h;h++)if(!strncmp(h,n,l))return (char*)h;return 0;}
__attribute__((weak)) size_t strspn(const char *s,const char *a){size_t n=0;while(s[n]&&strchr(a,s[n]))n++;return n;}
__attribute__((weak)) size_t strcspn(const char *s,const char *r){size_t n=0;while(s[n]&&!strchr(r,s[n]))n++;return n;}
__attribute__((weak)) char *strpbrk(const char *s,const char *a){for(;*s;s++)if(strchr(a,*s))return (char*)s;return 0;}
static char *tok_save;
__attribute__((weak)) char *strtok(char *s,const char *d){if(!s)s=tok_save;if(!s)return 0;s+=strspn(s,d);if(!*s){tok_save=0;return 0;}char *e=s+strcspn(s,d);if(*e){*e=0;tok_save=e+1;}else tok_save=0;return s;}
__attribute__((weak)) char *strerror(int e){(void)e;return (char*)"chyba";}
/* ---------- ctype.h ---------- */
__attribute__((weak)) int isdigit(int c){return c>='0'&&c<='9';} __attribute__((weak)) int isupper(int c){return c>='A'&&c<='Z';} __attribute__((weak)) int islower(int c){return c>='a'&&c<='z';}
__attribute__((weak)) int isalpha(int c){return isupper(c)||islower(c);} __attribute__((weak)) int isalnum(int c){return isalpha(c)||isdigit(c);}
__attribute__((weak)) int isspace(int c){return c==' '||(c>=9&&c<=13);} __attribute__((weak)) int isblank(int c){return c==' '||c=='\t';} __attribute__((weak)) int iscntrl(int c){return c<32||c==127;}
__attribute__((weak)) int isprint(int c){return c>=32&&c<127;} __attribute__((weak)) int isgraph(int c){return c>32&&c<127;} __attribute__((weak)) int ispunct(int c){return isgraph(c)&&!isalnum(c);}
__attribute__((weak)) int isxdigit(int c){return isdigit(c)||(c>='a'&&c<='f')||(c>='A'&&c<='F');}
__attribute__((weak)) int tolower(int c){return isupper(c)?c+32:c;} __attribute__((weak)) int toupper(int c){return islower(c)?c-32:c;}
/* ---------- stdlib.h ---------- */
__attribute__((weak)) int abs(int x){return x<0?-x:x;} __attribute__((weak)) long labs(long x){return x<0?-x:x;} __attribute__((weak)) long long llabs(long long x){return x<0?-x:x;}
__attribute__((weak)) div_t div(int a,int b){div_t r;r.quot=a/b;r.rem=a%b;return r;} __attribute__((weak)) ldiv_t ldiv(long a,long b){ldiv_t r;r.quot=a/b;r.rem=a%b;return r;}
static int dval(int c){if(c>='0'&&c<='9')return c-'0';if(c>='a'&&c<='z')return c-'a'+10;if(c>='A'&&c<='Z')return c-'A'+10;return 99;}
__attribute__((weak)) unsigned long long strtoull(const char *s,char **end,int base){
  const char *p=s;while(isspace(*p))p++;int neg=0;if(*p=='-'){neg=1;p++;}else if(*p=='+')p++;
  if((base==0||base==16)&&p[0]=='0'&&(p[1]=='x'||p[1]=='X')&&dval(p[2])<16){p+=2;base=16;}
  else if(base==0)base=(p[0]=='0')?8:10;
  unsigned long long v=0;int any=0;while(dval(*p)<base){v=v*base+dval(*p);p++;any=1;}
  if(end)*end=(char*)(any?p:s);return neg?(unsigned long long)(-(long long)v):v;}
__attribute__((weak)) long long strtoll(const char *s,char **e,int b){return (long long)strtoull(s,e,b);}
__attribute__((weak)) unsigned long strtoul(const char *s,char **e,int b){return (unsigned long)strtoull(s,e,b);}
__attribute__((weak)) long strtol(const char *s,char **e,int b){return (long)strtoull(s,e,b);}
__attribute__((weak)) int atoi(const char *s){return (int)strtol(s,0,10);} __attribute__((weak)) long atol(const char *s){return strtol(s,0,10);} __attribute__((weak)) long long atoll(const char *s){return strtoll(s,0,10);}
__attribute__((weak)) double strtod(const char *s,char **end){
  const char *p=s;while(isspace(*p))p++;int neg=0;if(*p=='-'){neg=1;p++;}else if(*p=='+')p++;
  double v=0;int any=0;while(isdigit(*p)){v=v*10+(*p-'0');p++;any=1;}
  if(*p=='.'){p++;double f=0.1;while(isdigit(*p)){v+=(*p-'0')*f;f*=0.1;p++;any=1;}}
  if(any&&(*p=='e'||*p=='E')){const char *q=p+1;int en=0;if(*q=='-'){en=1;q++;}else if(*q=='+')q++;
    if(isdigit(*q)){int e=0;while(isdigit(*q)){e=e*10+(*q-'0');q++;}p=q;v*=pow(10.0,en?-e:e);}}
  if(end)*end=(char*)(any?p:s);return neg?-v:v;}
__attribute__((weak)) float strtof(const char *s,char **e){return (float)strtod(s,e);}
__attribute__((weak)) double atof(const char *s){return strtod(s,0);}
static unsigned long long rnext=1;
__attribute__((weak)) void srand(unsigned s){rnext=s;}
__attribute__((weak)) int rand(void){rnext=rnext*6364136223846793005ULL+1;return (int)((rnext>>32)&0x7fffffff);}
/* halda: jednoduchý alokátor nad pamětí WebAssembly */
extern unsigned char __heap_base;
static unsigned char *hend;
typedef struct blk{size_t size;struct blk *next;int free;}blk;
static blk *hhead;
static void *morecore(size_t n){
  if(!hend)hend=(unsigned char*)(((uintptr_t)&__heap_base+15)&~(uintptr_t)15);
  unsigned char *p=hend;size_t have=(size_t)__builtin_wasm_memory_size(0)*65536;
  if((size_t)(p+n)>have){size_t need=((size_t)(p+n)-have+65535)/65536;if(__builtin_wasm_memory_grow(0,need)==(size_t)-1)return 0;}
  hend=p+n;return p;}
__attribute__((weak)) void *malloc(size_t n){
  if(!n)n=1;n=(n+15)&~(size_t)15;
  for(blk *b=hhead;b;b=b->next)if(b->free&&b->size>=n){b->free=0;return (unsigned char*)b+sizeof(blk);}
  blk *b=(blk*)morecore(n+sizeof(blk)+(16-sizeof(blk)%16)%16);if(!b)return 0;
  b->size=n;b->free=0;b->next=hhead;hhead=b;return (unsigned char*)b+sizeof(blk);}
__attribute__((weak)) void free(void *p){if(p)((blk*)((unsigned char*)p-sizeof(blk)))->free=1;}
__attribute__((weak)) void *calloc(size_t a,size_t b){size_t n=a*b;void *p=malloc(n);if(p)memset(p,0,n);return p;}
__attribute__((weak)) void *realloc(void *p,size_t n){if(!p)return malloc(n);blk *b=(blk*)((unsigned char*)p-sizeof(blk));if(b->size>=n)return p;void *q=malloc(n);if(q){memcpy(q,p,b->size);free(p);}return q;}
static void swapb(unsigned char *a,unsigned char *b,size_t n){while(n--){unsigned char t=*a;*a++=*b;*b++=t;}}
__attribute__((weak)) void qsort(void *base,size_t n,size_t sz,int(*cmp)(const void*,const void*)){
  unsigned char *a=base;if(n<2)return;
  /* halda (heap sort): bez rekurze, vždy O(n log n) */
  for(size_t i=n/2;i-->0;){size_t r=i;for(;;){size_t c=2*r+1;if(c>=n)break;if(c+1<n&&cmp(a+c*sz,a+(c+1)*sz)<0)c++;if(cmp(a+r*sz,a+c*sz)>=0)break;swapb(a+r*sz,a+c*sz,sz);r=c;}}
  for(size_t e=n-1;e>0;e--){swapb(a,a+e*sz,sz);size_t r=0;for(;;){size_t c=2*r+1;if(c>=e)break;if(c+1<e&&cmp(a+c*sz,a+(c+1)*sz)<0)c++;if(cmp(a+r*sz,a+c*sz)>=0)break;swapb(a+r*sz,a+c*sz,sz);r=c;}}}
__attribute__((weak)) void *bsearch(const void *k,const void *base,size_t n,size_t sz,int(*cmp)(const void*,const void*)){
  size_t lo=0,hi=n;while(lo<hi){size_t m=(lo+hi)/2;const unsigned char *p=(const unsigned char*)base+m*sz;int c=cmp(k,p);if(!c)return (void*)p;if(c<0)hi=m;else lo=m+1;}return 0;}
static char *utoab(unsigned long long v,char *s,int base,int neg){char t[70];int n=0;if(base<2||base>36){*s=0;return s;}do{int d=(int)(v%base);t[n++]=d<10?'0'+d:'a'+d-10;v/=base;}while(v);
  char *o=s;if(neg)*o++='-';while(n)*o++=t[--n];*o=0;return s;}
__attribute__((weak)) char *itoa(int v,char *s,int b){return (b==10&&v<0)?utoab((unsigned long long)(-(long long)v),s,10,1):utoab((unsigned)v,s,b,0);}
__attribute__((weak)) char *ltoa(long v,char *s,int b){return (b==10&&v<0)?utoab((unsigned long long)(-(long long)v),s,10,1):utoab((unsigned long)v,s,b,0);}
__attribute__((weak)) char *utoa(unsigned v,char *s,int b){return utoab(v,s,b,0);} __attribute__((weak)) char *ultoa(unsigned long v,char *s,int b){return utoab(v,s,b,0);}
__attribute__((weak)) void abort(void){__builtin_trap();} __attribute__((weak)) void exit(int c){(void)c;__builtin_trap();}
/* ---------- time.h ---------- */
__attribute__((weak)) clock_t clock(void){return (clock_t)hw_in(60);}
__attribute__((weak)) time_t time(time_t *t){time_t s=(time_t)(hw_in(60)/1000);if(t)*t=s;return s;}
/* ---------- stdio.h ---------- */
struct sim_FILE{int id;};
static FILE fin={0},fout={1},ferr={2};
FILE *stdin=&fin,*stdout=&fout,*stderr=&ferr;
typedef struct{char *buf;size_t cap;size_t n;int con;}OUTS;
static char conbuf[256];static int conn;
static void conflush(void){if(conn){conbuf[conn]=0;hw_msg(5,conbuf,0);conn=0;}}
static void putc_(OUTS *o,char c){
  if(o->con){if(c=='\n'){conflush();return;}if(conn>=255)conflush();conbuf[conn++]=c;}
  else{if(o->n+1<o->cap)o->buf[o->n]=c;}o->n++;}
static void puts_(OUTS *o,const char *s,int n){for(int i=0;i<n;i++)putc_(o,s[i]);}
static void pad_(OUTS *o,char c,int n){while(n-->0)putc_(o,c);}
static double perr(double a,double b,double p){double c=134217729.0*a,ah=c-(c-a),al=a-ah;c=134217729.0*b;double bh=c-(c-b),bl=b-bh;return ((ah*bh-p)+ah*bl+al*bh)+al*bl;}
static double rnd_exact(double v,double sc){ /* zaokrouhlení v*sc podle přesné hodnoty (jako glibc) */
  double p=v*sc,fl=floor(p);if(p-fl==0.5){double e=perr(v,sc,p);if(e>0)return fl+1.0;if(e<0)return fl;}return rint(p);}
static int fmtfloat(char *out,double v,int prec,char conv,int alt){
  /* %f %e %g; vrací délku v out (bez znaménka) */
  int n=0;char *p=out;
  if(isnan(v)){strcpy(p,"nan");return 3;} if(isinf(v)){strcpy(p,"inf");return 3;}
  if(prec<0)prec=6;
  int upper=(conv=='E'||conv=='G');char cl=conv|32;
  int useE=(cl=='e');
  int exp10=0;
  if(cl=='g'){ if(prec==0)prec=1; if(v==0)exp10=0; else{double a=v;exp10=(int)floor(log10(a));double t=a/pow(10.0,exp10);if(t>=10.0){exp10++;}else if(t<1.0){exp10--;}}
    if(exp10<-4||exp10>=prec){useE=1;prec=prec-1;}else{prec=prec-1-exp10;} cl='g'; }
  char tmp[400];int t=0;
  if(useE){
    int e=0;double m=v;if(m!=0){e=(int)floor(log10(m));m=m/pow(10.0,e);if(m>=10.0){m/=10.0;e++;}else if(m<1.0){m*=10.0;e--;}}
    double sc=pow(10.0,prec);double r=rint(m*sc);if(r>=10.0*sc){r/=10.0;e++;}
    unsigned long long ip=(unsigned long long)r;char d[40];int dn=0;do{d[dn++]='0'+(int)(ip%10);ip/=10;}while(ip);while(dn<prec+1)d[dn++]='0';
    tmp[t++]=d[dn-1];if(prec>0||alt)tmp[t++]='.';for(int i=dn-2;i>=0;i--)tmp[t++]=d[i];
    if(cl=='g'&&!alt&&prec>0){int z=t;while(z>0&&tmp[z-1]=='0')z--;if(z>0&&tmp[z-1]=='.')z--;t=z;}
    tmp[t++]=upper?'E':'e';int ee=e<0?-e:e;tmp[t++]=e<0?'-':'+';if(ee<10)tmp[t++]='0';char d2[8];int k=0;do{d2[k++]='0'+ee%10;ee/=10;}while(ee);while(k)tmp[t++]=d2[--k];
  }else{
    if(prec>17)prec=17;
    if(v>=1e18){ /* velká čísla: celé části bez desetinných */
      char d[400];int dn=0;double x=v;int ex=(int)floor(log10(x));for(int i=0;i<=ex&&dn<380;i++){double p10=pow(10.0,ex-i);int dg=(int)(x/p10);if(dg>9)dg=9;d[dn++]='0'+dg;x-=dg*p10;if(x<0)x=0;}
      for(int i=0;i<dn;i++)tmp[t++]=d[i]; if(prec>0||alt)tmp[t++]='.'; for(int i=0;i<prec;i++)tmp[t++]='0';
    }else{
      double sc=pow(10.0,prec);unsigned long long ip,fp;
      if(v*sc<9.0e18){unsigned long long P=1;for(int i=0;i<prec;i++)P*=10;unsigned long long Rr=(unsigned long long)rnd_exact(v,sc);ip=Rr/P;fp=Rr%P;}
      else{double ipart=floor(v);double fr=v-ipart;double fi=rint(fr*sc);if(fi>=sc){ipart+=1.0;fi-=sc;}ip=(unsigned long long)ipart;fp=(unsigned long long)fi;}
      char d[40];int dn=0;do{d[dn++]='0'+(int)(ip%10);ip/=10;}while(ip);while(dn)tmp[t++]=d[--dn];
      if(prec>0||alt){tmp[t++]='.';char f[40];int fn=0;for(int i=0;i<prec;i++){f[fn++]='0'+(int)(fp%10);fp/=10;}while(fn)tmp[t++]=f[--fn];}
      if(cl=='g'&&!alt&&prec>0){int z=t;while(z>0&&tmp[z-1]=='0')z--;if(z>0&&tmp[z-1]=='.')z--;t=z;}
    }
  }
  for(int i=0;i<t;i++)p[n++]=tmp[i];p[n]=0;return n;
}
static int vfmt(OUTS *o,const char *f,va_list ap){
  for(;*f;f++){
    if(*f!='%'){putc_(o,*f);continue;}
    f++;int left=0,zero=0,plus=0,space=0,alt=0,w=0,prec=-1;
    for(;;f++){if(*f=='-')left=1;else if(*f=='0')zero=1;else if(*f=='+')plus=1;else if(*f==' ')space=1;else if(*f=='#')alt=1;else break;}
    if(*f=='*'){w=va_arg(ap,int);if(w<0){left=1;w=-w;}f++;}else while(*f>='0'&&*f<='9'){w=w*10+(*f-'0');f++;}
    if(*f=='.'){f++;prec=0;if(*f=='*'){prec=va_arg(ap,int);f++;}else while(*f>='0'&&*f<='9'){prec=prec*10+(*f-'0');f++;}}
    int lng=0;for(;;f++){if(*f=='l')lng++;else if(*f=='h'||*f=='z'||*f=='j'||*f=='t'||*f=='L')lng+=(*f=='z'||*f=='j'||*f=='t')?1:0;else break;}
    char c=*f;if(!c)break;
    char buf[420];const char *s=buf;int len=0;char sign=0;int numeric=0;
    if(c=='d'||c=='i'){long long v=lng>=2?va_arg(ap,long long):lng==1?va_arg(ap,long):va_arg(ap,int);
      unsigned long long u=v<0?(unsigned long long)(-(v+1))+1:(unsigned long long)v;if(v<0)sign='-';else if(plus)sign='+';else if(space)sign=' ';
      char t[24];int n=0;do{t[n++]='0'+(int)(u%10);u/=10;}while(u);while(n<prec)t[n++]='0';if(prec==0&&v==0)n=0;while(n)buf[len++]=t[--n];numeric=(prec<0);}
    else if(c=='u'||c=='x'||c=='X'||c=='o'||c=='p'){unsigned long long u;if(c=='p'){u=(unsigned long long)(uintptr_t)va_arg(ap,void*);c='x';alt=1;}else u=lng>=2?va_arg(ap,unsigned long long):lng==1?va_arg(ap,unsigned long):va_arg(ap,unsigned);
      int b=(c=='u')?10:(c=='o')?8:16;char t[40];int n=0;do{int d=(int)(u%b);t[n++]=d<10?'0'+d:(c=='X'?'A':'a')+d-10;u/=b;}while(u);while(n<prec)t[n++]='0';if(prec==0&&u==0&&n==1&&t[0]=='0')n=0;
      if(alt&&(c=='x'||c=='X')&&!(n==1&&t[0]=='0')){buf[len++]='0';buf[len++]=c;}else if(alt&&c=='o'&&(n==0||t[n-1]!='0'))buf[len++]='0';while(n)buf[len++]=t[--n];numeric=(prec<0);}
    else if(c=='c'){buf[0]=(char)va_arg(ap,int);len=1;}
    else if(c=='s'){s=va_arg(ap,const char*);if(!s)s="(null)";len=0;while(s[len]&&(prec<0||len<prec))len++;}
    else if(c=='f'||c=='F'||c=='e'||c=='E'||c=='g'||c=='G'){double v=va_arg(ap,double);if(v<0||(v==0&&__builtin_signbit(v))){sign='-';v=-v;}else if(plus)sign='+';else if(space)sign=' ';
      len=fmtfloat(buf,v,prec,c,alt);numeric=!(isnan(v)||isinf(v));}
    else if(c=='%'){buf[0]='%';len=1;}
    else{buf[0]='%';buf[1]=c;len=2;}
    int total=len+(sign?1:0);int padn=w>total?w-total:0;
    if(!left&&!(zero&&numeric))pad_(o,' ',padn);
    if(sign)putc_(o,sign);
    if(!left&&zero&&numeric)pad_(o,'0',padn);
    puts_(o,s,len);
    if(left)pad_(o,' ',padn);
  }
  return (int)o->n;
}
__attribute__((weak)) int vsnprintf(char *b,size_t c,const char *f,va_list ap){OUTS o={b,c,0,0};int r=vfmt(&o,f,ap);if(c)b[o.n<c?o.n:c-1]=0;return r;}
__attribute__((weak)) int vsprintf(char *b,const char *f,va_list ap){return vsnprintf(b,(size_t)1<<30,f,ap);}
__attribute__((weak)) int snprintf(char *b,size_t c,const char *f,...){va_list ap;va_start(ap,f);int r=vsnprintf(b,c,f,ap);va_end(ap);return r;}
__attribute__((weak)) int sprintf(char *b,const char *f,...){va_list ap;va_start(ap,f);int r=vsnprintf(b,(size_t)1<<30,f,ap);va_end(ap);return r;}
__attribute__((weak)) int vprintf(const char *f,va_list ap){OUTS o={0,0,0,1};return vfmt(&o,f,ap);}
__attribute__((weak)) int vfprintf(FILE *fl,const char *f,va_list ap){(void)fl;return vprintf(f,ap);}
__attribute__((weak)) int printf(const char *f,...){va_list ap;va_start(ap,f);int r=vprintf(f,ap);va_end(ap);return r;}
__attribute__((weak)) int fprintf(FILE *fl,const char *f,...){(void)fl;va_list ap;va_start(ap,f);int r=vprintf(f,ap);va_end(ap);return r;}
__attribute__((weak)) int putchar(int c){OUTS o={0,0,0,1};putc_(&o,(char)c);return c;}
__attribute__((weak)) int fputc(int c,FILE *f){(void)f;return putchar(c);} __attribute__((weak)) int putc(int c,FILE *f){(void)f;return putchar(c);}
__attribute__((weak)) int puts(const char *s){OUTS o={0,0,0,1};puts_(&o,s,(int)strlen(s));putc_(&o,'\n');return 0;}
__attribute__((weak)) int fputs(const char *s,FILE *f){(void)f;OUTS o={0,0,0,1};puts_(&o,s,(int)strlen(s));return 0;}
__attribute__((weak)) int fflush(FILE *f){(void)f;conflush();return 0;}
__attribute__((weak)) void __sim_assert_fail(const char *e,const char *file,int line){printf("assert selhal: %s (%s:%d)\n",e,file,line);__builtin_trap();}
/* ---------- sscanf (základní) ---------- */
__attribute__((weak)) int sscanf(const char *s,const char *f,...){
  va_list ap;va_start(ap,f);int cnt=0;
  for(;*f;f++){
    if(isspace(*f)){while(isspace(*s))s++;continue;}
    if(*f!='%'){if(*s!=*f)break;s++;continue;}
    f++;int skip=0,w=0,lng=0;if(*f=='*'){skip=1;f++;}while(isdigit(*f)){w=w*10+(*f-'0');f++;}
    while(*f=='l'||*f=='h'){if(*f=='l')lng++;f++;}
    char c=*f;if(c!='c'&&c!='%')while(isspace(*s))s++;
    if(!*s&&c!='%')break;
    if(c=='d'||c=='i'||c=='u'||c=='x'||c=='X'||c=='o'){char *e;long long v=(c=='u')?(long long)strtoull(s,&e,10):strtoll(s,&e,c=='x'||c=='X'?16:c=='o'?8:(c=='i'?0:10));if(e==s)break;s=e;
      if(!skip){if(lng>=2)*va_arg(ap,long long*)=v;else if(lng==1)*va_arg(ap,long*)=(long)v;else *va_arg(ap,int*)=(int)v;cnt++;}}
    else if(c=='f'||c=='e'||c=='g'){char *e;double v=strtod(s,&e);if(e==s)break;s=e;if(!skip){if(lng)*va_arg(ap,double*)=v;else *va_arg(ap,float*)=(float)v;cnt++;}}
    else if(c=='s'){char *d=skip?0:va_arg(ap,char*);int n=0;while(*s&&!isspace(*s)&&(!w||n<w)){if(d)d[n]=*s;n++;s++;}if(d)d[n]=0;if(!skip)cnt++;}
    else if(c=='c'){char *d=skip?0:va_arg(ap,char*);if(d)*d=*s;s++;if(!skip)cnt++;}
    else if(c=='%'){if(*s!='%')break;s++;}
    else break;
  }
  va_end(ap);return cnt;
}
