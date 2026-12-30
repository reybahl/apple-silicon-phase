#include <pthread.h>
#include <pthread/qos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <mach/mach_time.h>
#include <sys/sysctl.h>
#include <time.h>
typedef uint64_t U;
typedef struct {U i,c,u,k;} Count;
typedef struct {Count s[2];U ns,ret;} Sample;
extern int thread_selfcounts(uint32_t,void*,size_t);
static U state=2026122223ULL;
static U rng(void){state^=state<<13;state^=state>>7;return state^=state<<17;}
static volatile U sink;
static U now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC_RAW,&t);return (U)t.tv_sec*1000000000ULL+t.tv_nsec;}
static void setup(const char*arg){
 int n=0;size_t sz=sizeof n;
 if(sysctlbyname("hw.nperflevels",&n,&sz,NULL,0)||n!=2)abort();
 if(pthread_set_qos_class_self_np(*arg=='E'?QOS_CLASS_BACKGROUND:QOS_CLASS_USER_INTERACTIVE,0))abort();
 U end=now()+250000000ULL;while(now()<end)sink+=rng();
}
static inline void snap(Count*x){if(thread_selfcounts(4,x,2*sizeof *x))abort();}
static inline Sample delta(Count*a,Count*b,U ns,U ret){
 Sample r={.ns=ns,.ret=ret};for(int i=0;i<2;i++)r.s[i]=(Count){b[i].i-a[i].i,b[i].c-a[i].c,b[i].u-a[i].u,b[i].k-a[i].k};return r;
}
static void printsample(Sample r){
 printf(",%llu",r.ns);for(int j=0;j<2;j++){Count v=r.s[j];printf(",%llu,%llu,%llu,%llu",v.i,v.c,v.u,v.k);}
}
static void header(const char*first){printf("%s",first);for(int j=0;j<2;j++)printf(",%c_ns,%c_Pi,%c_Pc,%c_Pu,%c_Pk,%c_Ei,%c_Ec,%c_Eu,%c_Ek",'a'+j,'a'+j,'a'+j,'a'+j,'a'+j,'a'+j,'a'+j,'a'+j,'a'+j);puts("");}
static void randomize(int*b,int n){for(int j=0;j<n;j++){int p=rng()%(j+1);b[j]=j%2;int t=b[j];b[j]=b[p];b[p]=t;}}
