/* Independent second implementation: direct scan, no stopping bound.
   For each n=2..10^6 scan i=1..n-1 until p[n-i]*p[n+i] > p[n]^2;
   bad n are scanned over all i.  Compares against shipped files. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void){
 int N=1000000, LIM=40000000;
 char*comp=calloc(LIM+1,1); int*p=malloc(sizeof(int)*2500000); int pc=0;
 for(int i=2;i<=LIM;i++) if(!comp[i]){p[pc++]=i; if((long long)i*i<=LIM) for(long long j=1LL*i;j<=LIM;j+=i) comp[j]=1;}
 if(pc<2*N){fprintf(stderr,"not enough primes\n");return 1;}
 FILE*fb=fopen("bad453.txt","r"),*fr=fopen("records453.txt","r"),*fh=fopen("hist453.txt","r");
 if(!fb||!fr||!fh){fprintf(stderr,"missing data file\n");return 1;}
 long hist[100000]={0}; int maxleast=0; long badc=0;
 int bn,bp; int haveb=fscanf(fb,"%d %d",&bn,&bp)==2;
 int rn,rp,rw; int haver=fscanf(fr,"%d %d %d",&rn,&rp,&rw)==3;
 for(int n=2;n<=N;n++){
   long long sq=1LL*p[n-1]*p[n-1]; int found=0;
   for(int i=1;i<n;i++) if(1LL*p[n-i-1]*p[n+i-1]>sq){found=i;break;}
   if(!found){badc++;
     if(!haveb||bn!=n||bp!=p[n-1]){fprintf(stderr,"bad mismatch at n=%d\n",n);return 1;}
     haveb=fscanf(fb,"%d %d",&bn,&bp)==2;
   } else {hist[found]++;
     if(found>maxleast){maxleast=found;
       if(!haver||rn!=n||rp!=p[n-1]||rw!=found){fprintf(stderr,"record mismatch at n=%d\n",n);return 1;}
       haver=fscanf(fr,"%d %d %d",&rn,&rp,&rw)==3;
     }}
 }
 if(haveb||haver){fprintf(stderr,"extra rows in bad/records\n");return 1;}
 int hi; long hc;
 for(int i=1;i<=maxleast;i++){
   if(fscanf(fh,"%d %ld",&hi,&hc)!=2||hi!=i||hc!=hist[i]){fprintf(stderr,"hist mismatch i=%d\n",i);return 1;}
 }
 if(fscanf(fh,"%d %ld",&hi,&hc)==2){fprintf(stderr,"extra hist rows\n");return 1;}
 printf("verify2: bad=%ld maxleast=%d direct-scan agreement OK\n",badc,maxleast);
 return 0;
}
