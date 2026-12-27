#include "types.h"
#include "user.h"
int p[8];
void sp(int n){ int i; for(i=0;i<n;i++){ p[i]=fork(); if(p[i]==0){ sleep(300); for(;;); } } }
void ka(int n){ int i; for(i=0;i<n;i++) kill(p[i]); for(i=0;i<n;i++) wait(); }
int e(int i,int x,int d){ exec_time(p[i],x); deadline(p[i],d); return sched_policy(p[i],0); }
int r(int i,int x,int d){ exec_time(p[i],x); rate(p[i],d); return sched_policy(p[i],1); }
int main(void){
  int a,b,c;
  sp(2); a=r(0,100,1); ka(2); sp(2); b=r(0,101,1); ka(2); printf(1,"n=1: 100pc %d (0) 101pc %d (-22)\n",a,b);
  sp(2); a=r(0,41,1); b=r(1,41,1); ka(2); printf(1,"n=2: 41+41 %d %d (0 0)\n",a,b);
  sp(2); a=r(0,41,1); b=r(1,42,1); ka(2); printf(1,"n=2: 41+42 %d %d (0 -22)\n",a,b);
  sp(3); a=r(0,25,1); b=r(1,26,1); c=r(2,26,1); ka(3); printf(1,"n=3: 77pc %d %d %d (0 0 0)\n",a,b,c);
  sp(3); a=r(0,26,1); b=r(1,26,1); c=r(2,26,1); ka(3); printf(1,"n=3: 78pc %d %d %d (0 0 -22)\n",a,b,c);
  sp(2); a=e(0,5,50); b=r(1,1,5); ka(2); printf(1,"edf then rm %d %d (0 -22)\n",a,b);
  sp(2); a=r(0,1,5); b=e(1,5,50); ka(2); printf(1,"rm then edf %d %d (0 -22)\n",a,b);
  sp(2); exec_time(p[0],5); deadline(p[0],50); a=sched_policy(p[0],1); exec_time(p[1],5); rate(p[1],5); b=sched_policy(p[1],0); ka(2); printf(1,"rm w/o rate %d, edf w/o deadline %d (-22 -22)\n",a,b);
  sp(3); a=e(0,5,10); b=e(1,5,10); c=e(2,1,1000); ka(3); printf(1,"edf halves %d %d +0.1 %d (0 0 -22)\n",a,b,c);
  sp(3); a=e(0,10,30); b=e(1,10,30); c=e(2,10,30); ka(3); printf(1,"edf thirds %d %d %d (0 0 0)\n",a,b,c);
printf(1,"sched_check finished\n"); exit();
}
