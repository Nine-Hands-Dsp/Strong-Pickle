// modele rapide + mesures facon Klone. g++ -O3 -march=native -ffast-math -fopenmp -shared -fPIC
#include <cmath>
#include <vector>
#include <complex>
#include <algorithm>
#include <cstring>
using namespace std; typedef complex<double> C; const double PI=M_PI, FS=48000; const int OS=4; const double FO=FS*OS;
struct FFT{int n;vector<C>w;vector<int>r;FFT(int n):n(n),w(n/2),r(n){for(int i=0;i<n/2;i++)w[i]=polar(1.0,-2*PI*i/n);int L=__builtin_ctz(n);for(int i=0;i<n;i++){int x=0;for(int b=0;b<L;b++)if(i>>b&1)x|=1<<(L-1-b);r[i]=x;}}
 void go(vector<C>&a,bool inv=false)const{for(int i=0;i<n;i++)if(i<r[i])swap(a[i],a[r[i]]);for(int l=2;l<=n;l<<=1){int h=l/2,s=n/l;for(int i=0;i<n;i+=l)for(int k=0;k<h;k++){C t=w[k*s];if(inv)t=conj(t);C&x=a[i+k];C&y=a[i+k+h];double re=y.real()*t.real()-y.imag()*t.imag(),im=y.real()*t.imag()+y.imag()*t.real();C u=x;x=C(u.real()+re,u.imag()+im);y=C(u.real()-re,u.imag()-im);}}if(inv)for(auto&v:a)v/=n;}};
struct Bq{double b0=1,b1=0,b2=0,a1=0,a2=0,z1=0,z2=0;inline double p(double x){double y=b0*x+z1;z1=b1*x-a1*y+z2;z2=b2*x-a2*y;return y;}
 void s(double B0,double B1,double B2,double A0,double A1,double A2){b0=B0/A0;b1=B1/A0;b2=B2/A0;a1=A1/A0;a2=A2/A0;}
 void lp(double f,double q,double sr=FO){f=min(f,sr*.45);double w=2*PI*f/sr,c=cos(w),al=sin(w)/(2*q);s((1-c)/2,1-c,(1-c)/2,1+al,-2*c,1-al);}
 void hp(double f,double q,double sr=FO){f=min(f,sr*.45);double w=2*PI*f/sr,c=cos(w),al=sin(w)/(2*q);s((1+c)/2,-1-c,(1+c)/2,1+al,-2*c,1-al);}
 void lp1(double f,double sr=FO){double k=tan(PI*min(f,sr*.45)/sr);s(k,k,0,1+k,k-1,0);}
 void hp1(double f,double sr=FO){double k=tan(PI*min(f,sr*.45)/sr);s(1,-1,0,1+k,k-1,0);}
 void pk(double f,double q,double db,double sr=FO){double A=pow(10,db/40),w=2*PI*f/sr,c=cos(w),al=sin(w)/(2*q);s(1+al*A,-2*c,1-al*A,1+al/A,-2*c,1-al/A);}
 void hs(double f,double db,double sr=FO){double A=pow(10,db/40),w=2*PI*f/sr,c=cos(w),sn=sin(w),al=sn/2*sqrt(2.0),sa=2*sqrt(A)*al;s(A*((A+1)+(A-1)*c+sa),-2*A*((A-1)+(A+1)*c),A*((A+1)+(A-1)*c-sa),(A+1)-(A-1)*c+sa,2*((A-1)-(A+1)*c),(A+1)-(A-1)*c-sa);}
 void ls(double f,double db,double sr=FO){double A=pow(10,db/40),w=2*PI*f/sr,c=cos(w),sn=sin(w),al=sn/2*sqrt(2.0),sa=2*sqrt(A)*al;s(A*((A+1)-(A-1)*c+sa),2*A*((A-1)-(A+1)*c),A*((A+1)-(A-1)*c-sa),(A+1)+(A-1)*c+sa,-2*((A-1)+(A+1)*c),(A+1)+(A-1)*c-sa);}
};
struct Up{static const int T=64;float h[T],hu[2*T/OS]={},hd[2*T]={};int pu=0,pd=0;Up(){double s=0;auto I0=[](double x){double s=1,t=1;for(int k=1;k<30;k++){t*=(x/2/k)*(x/2/k);s+=t;}return s;};for(int n=0;n<T;n++){double m=n-(T-1)*.5,x=2*.5/OS*.92*m,r=2.0*n/(T-1)-1;h[n]=(fabs(x)<1e-12?1:sin(PI*x)/(PI*x))*I0(6.5*sqrt(max(0.0,1-r*r)))/I0(6.5);s+=h[n];}for(auto&v:h)v/=s;}
 void up(float x,float*o){const int L=T/OS;pu=(pu+L-1)%L;hu[pu]=hu[pu+L]=x;for(int p=0;p<OS;p++){float a=0;for(int k=0;k<L;k++)a+=h[k*OS+p]*hu[pu+k];o[p]=a*OS;}}
 float dn(const float*i){for(int k=0;k<OS;k++){pd=(pd+T-1)%T;hd[pd]=hd[pd+T]=i[k];}float a=0;for(int k=0;k<T;k++)a+=h[k]*hd[pd+k];return a;}};
static inline double clip(double x,double n){double a=fabs(x);if(a<1e-9)return x;if(a>50)return copysign(1.0,x);return x*pow(1+pow(a,n),-1/n);}
enum{ // parametres effectifs (deja evalues pour un reglage)
 HP1F,HP1Q,HP2F,LP1F,LP1Q,G1,N1,HP3F,LP2F,LP2Q,G2,N2,TA,TLF,TLQ,TB,THF,TILTL,TILTLF,TILTH,TILTHF,SLP,G3,N3,BIAS,P1F,P1Q,P1G,P2F,P2Q,P2G,P3F,P3Q,P3G,HSF,HSG,OHF,OUT,HP2Q,HP3Q,LP3F,PPF,PZF,POF,POQ,NP};
struct Mod{Up os;Bq po,l3,a,b,c,d,e,tl,th,sl,sh,s1,s2,s3,p1,p2,p3,hs,oh1,oh2,pre2,dc;double G1_,G2_,G3_,n1,n2,n3,ta,tb,bias,out,cb;
 Mod(const double*p){a.hp(p[HP1F],p[HP1Q]);b.hp(p[HP2F],p[HP2Q]);c.lp(p[LP1F],p[LP1Q]);d.hp(p[HP3F],p[HP3Q]);l3.lp1(p[LP3F]);po.lp(p[POF],p[POQ]);e.lp(p[LP2F],p[LP2Q]);tl.lp(p[TLF],p[TLQ]);th.hp1(p[THF]);sl.ls(p[TILTLF],p[TILTL]);sh.hs(p[TILTHF],p[TILTH]);
  s1.lp(p[SLP],.5177);s2.lp(p[SLP],.7071);s3.lp(p[SLP],1.9319);p1.pk(p[P1F],p[P1Q],p[P1G]);p2.pk(p[P2F],p[P2Q],p[P2G]);p3.pk(p[P3F],p[P3Q],p[P3G]);hs.hs(p[HSF],p[HSG]);oh1.hp(p[OHF],.5412);oh2.hp(p[OHF],1.3066);dc.hp1(5);
  auto g=[](double d){return pow(10,d/20);};G1_=g(p[G1]);G2_=g(p[G2]);G3_=g(p[G3]);n1=p[N1];n2=p[N2];n3=p[N3];ta=g(p[TA]);tb=g(p[TB]);bias=p[BIAS];out=g(p[OUT]);cb=clip(bias,n2);}
 float s(float x){float u[OS];os.up(x,u);for(int i=0;i<OS;i++){double v=c.p(b.p(a.p(u[i])));v=clip(v*G1_,n1);v=e.p(d.p(v));v=clip(v*G2_+bias,n2)-cb;v=ta*tl.p(v)+tb*th.p(v);v=s3.p(s2.p(s1.p(sh.p(sl.p(v)))));v=clip(l3.p(v)*G3_,n3);u[i]=po.p(v);}
  double y=os.dn(u);return y;}
};
// post EQ a la frequence du projet
struct Post{Bq pz,p1,p2,p3,hs,oh1,oh2;double out;Post(const double*p){p1.pk(p[P1F],p[P1Q],p[P1G],FS);p2.pk(p[P2F],p[P2Q],p[P2G],FS);p3.pk(p[P3F],p[P3Q],p[P3G],FS);hs.hs(p[HSF],p[HSG],FS);oh1.hp(p[OHF],.5412,FS);oh2.hp(p[OHF],1.3066,FS);out=pow(10,p[OUT]/20);double kz=tan(PI*p[PZF]/FS),kp=tan(PI*p[PPF]/FS);pz.s(1+kz,kz-1,0,1+kp,kp-1,0);}
 double s(double x){x=pz.p(x);return out*oh2.p(oh1.p(hs.p(p3.p(p2.p(p1.p(x))))));}};
static void render(const double*p,const float*in,float*o,int n){Mod m(p);Post q(p);for(int i=0;i<n;i++)o[i]=q.s(m.s(in[i]));}
struct Ess{double T,R,amp=.0566;int len,n;vector<float>sig;vector<C>inv,ref;double rp=0;FFT*f;Ess(double T,double tail):T(T){R=log(1000.0);len=T*FS;sig.assign(len+(int)(tail*FS),0);for(int i=0;i<len;i++){double t=i/FS,g=min(1.0,min(t,T-t)/.01);sig[i]=amp*g*sin(2*PI*20*T/R*(exp(t*R/T)-1));}n=1;while(n<(int)sig.size()+len)n<<=1;f=new FFT(n);inv.assign(n,0);for(int i=0;i<len;i++)inv[i]=sig[len-1-i]*exp(-i/FS*R/T);f->go(inv);ref=dec(sig.data(),sig.size());double pk=0;for(int i=0;i<n;i++)if(fabs(ref[i].real())>pk){pk=fabs(ref[i].real());rp=i;}for(auto&v:inv)v/=pk;ref=dec(sig.data(),sig.size());}
 vector<C>dec(const float*y,int m)const{vector<C>a(n,0);for(int i=0;i<m&&i<n;i++)a[i]=y[i];f->go(a);for(int i=0;i<n;i++)a[i]*=inv[i];f->go(a,true);return a;}};
static FFT F32(32768);
static vector<C> spec(const vector<C>&x,long at){const int M=32768;vector<C>c(M,0);for(int i=0;i<M;i++){long k=at+i;if(k>=0&&k<(long)x.size())c[i]=x[k].real()*(i<M/2?1.0:.5+.5*cos(PI*(i-M/2)/(M/2)));}F32.go(c);return c;}
struct RefS{Ess E;vector<C>Rf;RefS(double T,double tail):E(T,tail){Rf=spec(E.ref,max(0L,(long)E.rp-256));}};
static void essOf(const RefS&S,const float*y,double*o){auto&E=S.E;auto ir=E.dec(y,E.sig.size());long c0=E.rp,pk=0;double pm=0;for(long i=max(0L,c0-96);i<min((long)ir.size(),c0+12000);i++)if(fabs(ir[i].real())>pm){pm=fabs(ir[i].real());pk=i;}
 const int M=32768;auto H=spec(ir,max(0L,pk-256));for(int b=0;b<31;b++){double hz=1000*pow(2,(b-17)/3.0),lo=hz*.891*M/FS,hi=hz*1.122*M/FS,s=0,w=0;for(int k=max(1,(int)lo);k<=(int)ceil(hi)&&k<M/2;k++){s+=norm(H[k]);w+=norm(S.Rf[k]);}o[b]=10*log10(max(1e-14,s/max(1e-14,w)));}
 double ref=.5*(o[13]+o[14]);o[35]=ref;for(int b=0;b<31;b++)o[b]=max(o[b]-ref,-60.0);auto en=[&](double a,double b){double e=0;for(long i=a;i<(long)b;i++)if(i>=0&&i<(long)ir.size())e+=ir[i].real()*ir[i].real();return e;};double sp=E.T/E.R*FS,lin=en(pk-96.0,pk+.5*sp*log(2.0))+1e-20;for(int h=2;h<=5;h++){double c=pk-sp*log(h),hf=.5*sp*min(log(h+1.0)-log(h),log(h)-log(h-1.0));o[29+h]=max(-100.0,10*log10(en(c-hf,c+hf)/lin));}}
static void sineOf(const double*p,double*o){const int N=9600+4800;/*440 Hz : 4800 ech = 44 periodes*/vector<float>x(N),y(N);for(int i=0;i<N;i++)x[i]=.125*sin(2*PI*440*i/FS);render(p,x.data(),y.data(),N);double all=0,m=0;for(int i=9600;i<N;i++)m+=y[i];m/=4800;for(int i=9600;i<N;i++)all+=(y[i]-m)*(y[i]-m);all/=4800;double h1=0,s=0;for(int h=1;h<=8;h++){C c=0;for(int i=9600;i<N;i++)c+=(double)y[i]*polar(1.0,-2*PI*440*h*i/FS);double q=2*norm(c)/4800/4800;if(h==1)h1=q;else s+=q;}o[36]=10*log10(max(1e-12,all/(.125*.125/2)))-3.0103*0;o[37]=10*log10(max(1e-12,s/max(1e-12,h1)));}
static RefS*S1=nullptr,*S2=nullptr;
extern "C"{
int np(){return NP;}
void init(){if(!S1){S1=new RefS(.6,.1);S2=new RefS(2.0,1.0);}}
void meas(const double*P,int m,double*O,int full){init();
#pragma omp parallel for schedule(dynamic)
for(int i=0;i<m;i++){auto&S=full?*S2:*S1;vector<float>y(S.E.sig.size());render(P+i*NP,S.E.sig.data(),y.data(),y.size());essOf(S,y.data(),O+i*38);sineOf(P+i*NP,O+i*38);}}
void rend(const double*P,int m,const float*in,float*out,int n){
#pragma omp parallel for
for(int i=0;i<m;i++)render(P+i*NP,in,out+(long)i*n,n);}
void essext(const float*y,double*o){init();essOf(*S2,y,o);}
void esssig(float*o){init();copy(S2->E.sig.begin(),S2->E.sig.end(),o);}
}
