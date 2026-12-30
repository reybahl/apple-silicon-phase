#include "counts.h"
#include <inttypes.h>
extern U probe(U,U*,U,U);
static _Alignas(16384) U cell[2048];
#ifdef AUDIT
static U saved[2][100];
#endif
__attribute__((noinline)) static Sample take(U n,U side,U seed,int timed){
 Count x[2]={{0}},y[2]={{0}};cell[8]=45;cell[9]=38;
 if(timed)snap(x);U t=now(),v=probe(n,cell+8,side,seed);U dt=now()-t;if(timed)snap(y);
#ifdef AUDIT
 memcpy(saved[side],cell+8,sizeof(saved[0]));
#endif
 sink+=v;
 return delta(x,y,dt,v);
}
int main(int argc,char**argv){
 if(argc<6)return 1;
 setup(argv[1]);U n=strtoull(argv[2],0,0);int N=atoi(argv[3]),timed=atoi(argv[5]);
 if(!n||N%2||N>100000||N<2)abort();
 state=strtoull(argv[4],0,0);
 int *flips=malloc(N*sizeof(int));randomize(flips,N);
 Sample (*rows)[2]=calloc(N,sizeof(*rows));
 for(int j=-24;j<N;j++){
  int f=j<0?j&1:flips[j];U seed=71385;
  if(argc>6)seed=rng();
#ifdef TEST
  n=1+rng()%31;
#endif
  Sample s[2];U word[2];
  for(int h=0,i=f;h<2;i^=1,h++){
   s[i]=take(n,i,seed,timed);word[i]=cell[8];
  }
#ifdef AUDIT
  if(memcmp(saved[0],saved[1],sizeof(saved[0]))){
   for(int i=0;i<100;i++)if(saved[0][i]!=saved[1][i])fprintf(stderr,"word%d differs: %llx %llx\n",i,saved[0][i],saved[1][i]);
   abort();
  }
#endif
  if(s[0].ret!=s[1].ret||word[0]!=word[1])abort();
  if(j>=0)memcpy(rows[j],s,sizeof s);
 }
#ifdef AUDIT
 fprintf(stderr,"cell, x0..x30, SP, NZCV, FPCR, FPSR, v0..31 identical for %d randomized pairs\n",N);
 for(int i=0;i<100;i++)printf("%d %016llx %016llx\n",i,saved[0][i],saved[1][i]);
#elif defined(TEST)
 printf("PASS %d randomized comparisons\n",N);
#else
 header("id,name,pair,first,n,seed");
 for(int j=0;j<N;j++){printf("0,%s,%d,%d,%llu,%s",argv[0],j,flips[j],n,argv[4]);printsample(rows[j][0]);printsample(rows[j][1]);puts("");}
#endif
}
