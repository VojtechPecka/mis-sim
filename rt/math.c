/* Matematika pro simulátor (bez závislosti na knihovně, přesnost zhruba 1e-15) */
#include <math.h>
#include <stdint.h>
typedef union { double d; uint64_t u; } D64;
static uint64_t bits(double x){D64 v; v.d=x; return v.u;}
static double frombits(uint64_t u){D64 v; v.u=u; return v.d;}
#define PIO2_1  1.57079632673412561417e+00
#define PIO2_2  6.07710050630396597660e-11
#define PIO2_3  2.02226624871116645580e-21
__attribute__((weak)) double fabs(double x){return __builtin_fabs(x);}
__attribute__((weak)) double sqrt(double x){return __builtin_sqrt(x);}
__attribute__((weak)) double floor(double x){return __builtin_floor(x);}
__attribute__((weak)) double ceil(double x){return __builtin_ceil(x);}
__attribute__((weak)) double trunc(double x){return __builtin_trunc(x);}
__attribute__((weak)) double copysign(double x,double y){return __builtin_copysign(x,y);}
__attribute__((weak)) double rint(double x){return __builtin_roundeven(x);}
__attribute__((weak)) double nearbyint(double x){return __builtin_roundeven(x);}
__attribute__((weak)) double round(double x){double t=__builtin_trunc(x); if(__builtin_fabs(x-t)>=0.5) t+=__builtin_copysign(1.0,x); return t;}
__attribute__((weak)) long lround(double x){return (long)round(x);} __attribute__((weak)) long long llround(double x){return (long long)round(x);}
__attribute__((weak)) long lrint(double x){return (long)rint(x);} __attribute__((weak)) long long llrint(double x){return (long long)rint(x);}
__attribute__((weak)) double fmin(double a,double b){return isnan(a)?b:isnan(b)?a:(a<b?a:b);}
__attribute__((weak)) double fmax(double a,double b){return isnan(a)?b:isnan(b)?a:(a>b?a:b);}
__attribute__((weak)) double fdim(double a,double b){return a>b?a-b:0.0;}
__attribute__((weak)) double fmod(double x,double y){
  if(y==0||isinf(x)||isnan(x)||isnan(y)) return NAN;
  if(isinf(y)) return x;
  double ax=__builtin_fabs(x), ay=__builtin_fabs(y);
  while(ax>=ay){ double t=ay; while(t*2<=ax) t*=2; ax-=t; }
  return x<0?-ax:ax;
}
__attribute__((weak)) double scalbn(double x,int n){
  if(x==0||isinf(x)||isnan(x)) return x;
  while(n>1000){x*=0x1p1000; n-=1000; if(isinf(x)) return x;}
  while(n<-1000){x*=0x1p-1000; n+=1000;}
  D64 v; v.u=(uint64_t)(0x3ff+n)<<52; return x*v.d;
}
__attribute__((weak)) double ldexp(double x,int n){return scalbn(x,n);}
__attribute__((weak)) double frexp(double x,int *e){
  if(x==0||isinf(x)||isnan(x)){*e=0;return x;}
  uint64_t u=bits(x); int ex=(int)((u>>52)&0x7ff);
  if(ex==0){x*=0x1p54; u=bits(x); ex=(int)((u>>52)&0x7ff)-54;}
  *e=ex-1022; return frombits((u&~(0x7ffULL<<52))|(0x3feULL<<52));
}
__attribute__((weak)) double modf(double x,double *ip){double t=__builtin_trunc(x); *ip=t; return isinf(x)?__builtin_copysign(0.0,x):x-t;}
/* sin/cos jádra (fdlibm) na intervalu |x| <= pi/4 */
static double ksin(double x){
  const double S1=-1.66666666666666324348e-01,S2=8.33333333332248946124e-03,S3=-1.98412698298579493134e-04,
  S4=2.75573137070700676789e-06,S5=-2.50507602534068634195e-08,S6=1.58969099521155010221e-10;
  double z=x*x; return x+x*z*(S1+z*(S2+z*(S3+z*(S4+z*(S5+z*S6)))));
}
static double kcos(double x){
  const double C1=4.16666666666666019037e-02,C2=-1.38888888888741095749e-03,C3=2.48015872894767294178e-05,
  C4=-2.75573143513906633035e-07,C5=2.08757232129817482790e-09,C6=-1.13596475577881948265e-11;
  double z=x*x; return 1.0-0.5*z+z*z*(C1+z*(C2+z*(C3+z*(C4+z*(C5+z*C6)))));
}
static int reduce(double x,double *r){
  double n=__builtin_roundeven(x*0.63661977236758134308);
  if(__builtin_fabs(n)>1e9){ x=fmod(x,6.283185307179586476925); n=__builtin_roundeven(x*0.63661977236758134308); }
  *r=((x-n*PIO2_1)-n*PIO2_2)-n*PIO2_3;
  return (int)((long long)n&3);
}
__attribute__((weak)) double sin(double x){
  if(isnan(x)||isinf(x)) return NAN;
  double r; int q=reduce(x,&r);
  switch(q){case 0:return ksin(r);case 1:return kcos(r);case 2:return -ksin(r);default:return -kcos(r);}
}
__attribute__((weak)) double cos(double x){
  if(isnan(x)||isinf(x)) return NAN;
  double r; int q=reduce(x,&r);
  switch(q){case 0:return kcos(r);case 1:return -ksin(r);case 2:return -kcos(r);default:return ksin(r);}
}
__attribute__((weak)) double tan(double x){
  if(isnan(x)||isinf(x)) return NAN;
  double r; int q=reduce(x,&r); double s=ksin(r),c=kcos(r);
  return (q&1)? -c/s : s/c;
}
__attribute__((weak)) double atan(double x){
  if(isnan(x)) return x;
  double sg=1; if(x<0){x=-x;sg=-1;}
  if(isinf(x)) return sg*1.57079632679489661923;
  double add=0, mul=1;
  if(x>1){x=1.0/x; add=1.57079632679489661923; mul=-1;}
  double base=0; if(x>0.2679491924311227){ /* tan(pi/12) */
    x=(x*1.7320508075688772-1.0)/(1.7320508075688772+x); base=0.52359877559829887308; }
  double z=x*x, p=0, t=x; /* řada x - x^3/3 + ... */
  for(int k=1;k<=41;k+=2){ p+=t/k; t*=-z; }
  double v=base+p;
  if(mul<0) v=add-v;
  return sg*v;
}
__attribute__((weak)) double atan2(double y,double x){
  if(isnan(x)||isnan(y)) return NAN;
  if(x==0&&y==0) return (__builtin_copysign(1.0,x)<0)?__builtin_copysign(3.14159265358979323846,y):__builtin_copysign(0.0,y);
  if(isinf(x)||isinf(y)){
    if(isinf(x)&&isinf(y)){ double v=(x>0)?0.78539816339744830962:2.35619449019234492885; return y<0?-v:v; }
    if(isinf(y)) return y<0?-1.57079632679489661923:1.57079632679489661923;
    return x>0?__builtin_copysign(0.0,y):__builtin_copysign(3.14159265358979323846,y);
  }
  if(x==0) return y<0?-1.57079632679489661923:1.57079632679489661923;
  double a=atan(y/x);
  if(x>0) return a;
  return y<0?a-3.14159265358979323846:a+3.14159265358979323846;
}
__attribute__((weak)) double asin(double x){ if(x>1||x<-1||isnan(x)) return NAN; return atan2(x,sqrt((1.0-x)*(1.0+x))); }
__attribute__((weak)) double acos(double x){ if(x>1||x<-1||isnan(x)) return NAN; return atan2(sqrt((1.0-x)*(1.0+x)),x); }
__attribute__((weak)) double exp(double x){
  if(isnan(x)) return x;
  if(x>709.782712893384) return HUGE_VAL;
  if(x<-745.2) return 0.0;
  double k=__builtin_roundeven(x*1.4426950408889634074);
  double r=(x-k*6.93147180369123816490e-01)-k*1.90821492927058770002e-10; /* ln2 hi/lo */
  double p=1, t=1; for(int i=1;i<=13;i++){ t*=r/i; p+=t; }
  return scalbn(p,(int)k);
}
__attribute__((weak)) double exp2(double x){ return exp(x*0.69314718055994530942); }
__attribute__((weak)) double expm1(double x){ if(__builtin_fabs(x)<1e-5) return x+0.5*x*x+x*x*x/6.0; return exp(x)-1.0; }
__attribute__((weak)) double log(double x){
  if(isnan(x)||x<0) return NAN;
  if(x==0) return -HUGE_VAL;
  if(isinf(x)) return x;
  int e; double m=frexp(x,&e); /* m in [0.5,1) */
  if(m<0.70710678118654752440){ m*=2; e--; }
  double s=(m-1.0)/(m+1.0), z=s*s, p=0, t=s;
  for(int k=1;k<=39;k+=2){ p+=t/k; t*=z; }
  return e*6.93147180559945286227e-01+e*2.319046813846299558e-17+2.0*p;
}
__attribute__((weak)) double log2(double x){ return log(x)*1.4426950408889634074; }
__attribute__((weak)) double log10(double x){ return log(x)*0.43429448190325182765; }
__attribute__((weak)) double log1p(double x){ if(__builtin_fabs(x)<1e-5) return x-0.5*x*x+x*x*x/3.0; return log(1.0+x); }
__attribute__((weak)) double pow(double x,double y){
  if(y==0) return 1.0;
  if(x==1) return 1.0;
  if(isnan(x)||isnan(y)) return NAN;
  double yi=__builtin_trunc(y); int yint=(yi==y);
  if(x==0){ if(y<0) return (yint&&fmod(y,2.0)!=0)?__builtin_copysign(HUGE_VAL,x):HUGE_VAL; return (yint&&fmod(y,2.0)!=0)?x:0.0; }
  if(isinf(y)){ double a=__builtin_fabs(x); if(a==1) return 1.0; return ((a>1)==(y>0))?HUGE_VAL:0.0; }
  if(yint&&__builtin_fabs(y)<=1024){
    long n=(long)y; int neg=n<0; if(neg)n=-n; double r=1, b=x;
    while(n){ if(n&1) r*=b; b*=b; n>>=1; }
    return neg?1.0/r:r;
  }
  if(x<0) return NAN;
  if(isinf(x)) return y>0?HUGE_VAL:0.0;
  return exp(y*log(x));
}
__attribute__((weak)) double cbrt(double x){ if(x==0||isinf(x)||isnan(x)) return x; double a=__builtin_fabs(x); double r=exp(log(a)/3.0);
  r=r-(r*r*r-a)/(3.0*r*r); return x<0?-r:r; }
__attribute__((weak)) double hypot(double x,double y){ return sqrt(x*x+y*y); }
static double ser(double x,const double *c,int n,int start,int step){ /* x^start * sum c[k] x^(step*k) */
  double z=x*x, p=0; for(int k=n-1;k>=0;k--) p=p*z+c[k]; (void)start;(void)step; return p; }
__attribute__((weak)) double sinh(double x){ double a=__builtin_fabs(x);
  if(a<0.5){ static const double c[]={1.0,1.0/6,1.0/120,1.0/5040,1.0/362880,1.0/39916800,1.0/6227020800.0,1.0/1307674368000.0}; return x*ser(x,c,8,0,0); }
  double e=exp(x); return 0.5*(e-1.0/e); }
__attribute__((weak)) double cosh(double x){ double e=exp(x); return 0.5*(e+1.0/e); }
__attribute__((weak)) double tanh(double x){ double a=__builtin_fabs(x); if(a>20) return x<0?-1.0:1.0;
  if(a<0.1){ static const double c[]={1.0,-1.0/3,2.0/15,-17.0/315,62.0/2835,-1382.0/155925,21844.0/6081075}; return x*ser(x,c,7,0,0); }
  double e=exp(2.0*x); return (e-1.0)/(e+1.0); }
__attribute__((weak)) double asinh(double x){ double a=__builtin_fabs(x);
  if(a<0.1){ static const double c[]={1.0,-1.0/6,3.0/40,-15.0/336,105.0/3456,-945.0/42240,10395.0/599040}; return x*ser(x,c,7,0,0); }
  double r=log(a+sqrt(a*a+1.0)); return x<0?-r:r; }
__attribute__((weak)) double acosh(double x){ if(x<1) return NAN; return log(x+sqrt((x-1.0)*(x+1.0))); }
__attribute__((weak)) double atanh(double x){ if(x>=1||x<=-1) return x==1?HUGE_VAL:x==-1?-HUGE_VAL:NAN;
  if(__builtin_fabs(x)<0.2){ static const double c[]={1.0,1.0/3,1.0/5,1.0/7,1.0/9,1.0/11,1.0/13,1.0/15,1.0/17,1.0/19}; return x*ser(x,c,10,0,0); }
  return 0.5*log((1.0+x)/(1.0-x)); }
/* varianty pro float */
#define F1(n) __attribute__((weak)) float n##f(float x){return (float)n((double)x);}
#define F2(n) __attribute__((weak)) float n##f(float x,float y){return (float)n((double)x,(double)y);}
F1(fabs) F1(sqrt) F1(cbrt) F1(floor) F1(ceil) F1(trunc) F1(round) F1(rint) F1(sin) F1(cos) F1(tan) F1(asin) F1(acos) F1(atan)
F1(sinh) F1(cosh) F1(tanh) F1(exp) F1(exp2) F1(log) F1(log2) F1(log10)
F2(hypot) F2(fmod) F2(fmin) F2(fmax) F2(copysign) F2(atan2) F2(pow)
__attribute__((weak)) float modff(float x,float *ip){double i; double f=modf((double)x,&i); *ip=(float)i; return (float)f;}
__attribute__((weak)) float frexpf(float x,int *e){return (float)frexp((double)x,e);}
__attribute__((weak)) float ldexpf(float x,int n){return (float)ldexp((double)x,n);}
__attribute__((weak)) long lroundf(float x){return lround((double)x);} __attribute__((weak)) long lrintf(float x){return lrint((double)x);}
