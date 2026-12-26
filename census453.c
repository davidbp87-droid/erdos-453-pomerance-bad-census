#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){int N=argc>1?atoi(argv[1]):1000000;int LIM=40000000;
char*comp=calloc(LIM+1,1);int*p=malloc(sizeof(int)*2500000);int pc=0;
for(int i=2;i<=LIM;i++){if(!comp[i]){p[pc++]=i;if((long long)i*i<=LIM)for(long long j=1LL*i;j<=LIM;j+=i)comp[j]=1;}}
if(pc<2*N){fprintf(stderr,"not enough primes\n");return 1;}
FILE*bad=fopen("bad453.txt","w");FILE*rec=fopen("records453.txt","w");
long badc=0;int maxleast=0;long hist[100000]={0};
for(int n=2;n<=N;n++){long long sq=1LL*p[n-1]*p[n-1];int found=0;
 /* stop bound: for i'>=i, p[n-i']<=p[n-i] and p[n+i']<=p[2n-2] (i'<n) */
 for(int i=1;i<n;i++){if(1LL*p[n-i-1]*p[2*n-2]<=sq)break;
   if(1LL*p[n-i-1]*p[n+i-1]>sq){found=i;break;}}
 if(!found){badc++;fprintf(bad,"%d %d\n",n,p[n-1]);}
 else {if(found<100000)hist[found]++;
   if(found>maxleast){maxleast=found;fprintf(rec,"%d %d %d\n",n,p[n-1],found);fflush(rec);}}
 if(n==10||n==100||n==1000||n==10000||n==100000||n==1000000)printf("checkpoint n=%d bad=%ld maxleast=%d\n",n,badc,maxleast);
}
fclose(bad);fclose(rec);
FILE*h=fopen("hist453.txt","w");for(int i=1;i<=maxleast;i++)fprintf(h,"%d %ld\n",i,hist[i]);fclose(h);
printf("N=%d bad=%ld maxleast=%d pN=%d\n",N,badc,maxleast,p[N-1]);}
