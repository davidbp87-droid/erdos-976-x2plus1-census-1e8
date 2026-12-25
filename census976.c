// Erdős #976, f(x)=x^2+1: P^+(m^2+1) for 1<=m<=N by segmented division
// by primes p=2 or p=1 mod 4, p<=N. Residual >1 is prime (see README).
// Tracks F(n)=max_{m<=n} P^+(m^2+1), records, min F(n)/n^2 on dyadic-ish
// intervals [10^k,10^{k+1}], endpoints, FNV-1a64 over (m,P^+) pairs.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

static uint64_t fnv = 1469598103934665603ULL;
static void fnv_u64(uint64_t x){ for(int i=0;i<8;i++){ fnv ^= (x>>(8*i))&0xff; fnv *= 1099511628211ULL; } }
static uint64_t powmod(uint64_t a,uint64_t e,uint64_t mod){
    uint64_t r=1; a%=mod;
    while(e){ if(e&1) r=(unsigned __int128)r*a%mod; a=(unsigned __int128)a*a%mod; e>>=1; }
    return r;
}
int main(int argc,char**argv){
    uint64_t N = argc>1?strtoull(argv[1],NULL,10):10000000ULL;
    uint64_t CH = argc>2?strtoull(argv[2],NULL,10):2000000ULL;
    const char* recpath = argc>3?argv[3]:NULL;
    // sieve primes <= N
    unsigned char* comp = calloc(N+1,1);
    for(uint64_t i=2;i*i<=N;i++) if(!comp[i]) for(uint64_t j=i*i;j<=N;j+=i) comp[j]=1;
    uint32_t* primes = malloc(sizeof(uint32_t)*(N/10+100));
    uint32_t* roots = malloc(sizeof(uint32_t)*(N/10+100));
    uint64_t np=0;
    for(uint64_t p=2;p<=N;p++) if(!comp[p] && (p==2 || p%4==1)){
        uint32_t r;
        if(p==2) r=1;
        else{
            uint64_t a=2;
            while(powmod(a,(p-1)/2,p)!=p-1) a++;
            r=(uint32_t)powmod(a,(p-1)/4,p);
            if((uint64_t)r*r%p != p-1){ fprintf(stderr,"root fail p=%llu\n",(unsigned long long)p); return 1; }
        }
        primes[np]=(uint32_t)p; roots[np]=r; np++;
    }
    free(comp);
    fprintf(stderr,"N=%llu relevant primes=%llu\n",(unsigned long long)N,(unsigned long long)np);
    uint64_t* cof = malloc(sizeof(uint64_t)*CH);
    uint64_t* pmax = malloc(sizeof(uint64_t)*CH);
    FILE* rec = recpath?fopen(recpath,"w"):NULL;
    if(rec) fprintf(rec,"m,Pplus\n");
    uint64_t F=0, Fwit=0, records=0;
    uint64_t plateau_start=1, best_plateau_len=0, best_plateau_lo=0, best_plateau_hi=0;
    // min ratio tracking per interval [10^k, min(10^{k+1},N)]
    struct { uint64_t lo,hi,bestn,bestwit; unsigned __int128 num; uint64_t den; } iv[12];
    int niv=0;
    for(uint64_t lo=10; lo<=N && niv<12; lo*=10){
        iv[niv].lo=lo; iv[niv].hi = lo*10<N?lo*10:N;
        iv[niv].bestn=0; iv[niv].num=0; iv[niv].den=1; iv[niv].bestwit=0; niv++;
        if(lo > N/10) break;
    }
    for(uint64_t L=1; L<=N; L+=CH){
        uint64_t R = L+CH; if(R>N+1) R=N+1;
        uint64_t len=R-L;
        for(uint64_t i=0;i<len;i++){ uint64_t m=L+i; cof[i]=m*m+1; pmax[i]=1; }
        for(uint64_t pi=0;pi<np;pi++){
            uint64_t p=primes[pi]; uint64_t r=roots[pi];
            for(int s=0;s<2;s++){
                uint64_t rr = s? (p-r)%p : r;
                if(p==2 && s==1) continue;
                uint64_t rem = L % p;
                uint64_t delta = (rr + p - rem) % p;
                for(uint64_t m=L+delta; m<R; m+=p){
                    uint64_t i=m-L;
                    while(cof[i]%p==0){ cof[i]/=p; pmax[i]=p; }
                }
            }
        }
        for(uint64_t i=0;i<len;i++){
            uint64_t m=L+i;
            uint64_t pp = pmax[i] > cof[i] ? pmax[i] : cof[i];
            fnv_u64(m); fnv_u64(pp);
            if(pp>F){
                if(F>0){ uint64_t plen=m-plateau_start;
                    if(plen>best_plateau_len){best_plateau_len=plen;best_plateau_lo=plateau_start;best_plateau_hi=m-1;} }
                F=pp; Fwit=m; records++; plateau_start=m;
                if(rec) fprintf(rec,"%llu,%llu\n",(unsigned long long)m,(unsigned long long)pp);
            }
            for(int k=0;k<niv;k++) if(m>=iv[k].lo && m<=iv[k].hi){
                // compare F/m^2 with iv[k].num/iv[k].den ; store num=F, den=m^2 reduced later
                if(iv[k].bestn==0 ||
                   (unsigned __int128)F*iv[k].den < iv[k].num*(unsigned __int128)m*m){
                    iv[k].num=F; iv[k].den=m*m; iv[k].bestn=m; iv[k].bestwit=Fwit;
                }
            }
            uint64_t t=m; while(t%10==0) t/=10; int ispow10=(t==1);
            if(ispow10 && m>=10)
                printf("ENDPOINT n=%llu F=%llu witness=%llu\n",
                    (unsigned long long)m,(unsigned long long)F,(unsigned long long)Fwit);
        }
        fprintf(stderr,"chunk [%llu,%llu) F=%llu records=%llu\n",
            (unsigned long long)L,(unsigned long long)R,
            (unsigned long long)F,(unsigned long long)records);
    }
    { uint64_t plen=N+1-plateau_start;
      if(plen>best_plateau_len){best_plateau_len=plen;best_plateau_lo=plateau_start;best_plateau_hi=N;} }
    if(rec) fclose(rec);
    printf("N=%llu F=%llu WITNESS=%llu RECORDS=%llu PLATEAU=[%llu,%llu] len=%llu FNV1A64=%016llx\n",
        (unsigned long long)N,(unsigned long long)F,(unsigned long long)Fwit,
        (unsigned long long)records,(unsigned long long)best_plateau_lo,
        (unsigned long long)best_plateau_hi,(unsigned long long)best_plateau_len,
        (unsigned long long)fnv);
    for(int k=0;k<niv;k++){
        // reduce num/den
        uint64_t num=(uint64_t)iv[k].num, den=iv[k].den;
        uint64_t a=num,b=den; while(b){uint64_t t=a%b;a=b;b=t;}
        printf("MINRATIO [%llu,%llu] %llu/%llu at n=%llu witness=%llu decimal=%.15f\n",
            (unsigned long long)iv[k].lo,(unsigned long long)iv[k].hi,
            (unsigned long long)(num/a),(unsigned long long)(den/a),
            (unsigned long long)iv[k].bestn,(unsigned long long)iv[k].bestwit,
            (double)num/(double)den);
    }
    return 0;
}
