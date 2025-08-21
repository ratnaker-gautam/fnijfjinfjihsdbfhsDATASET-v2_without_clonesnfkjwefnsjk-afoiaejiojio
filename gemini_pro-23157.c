//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef long long int ll;
int *w,**i,t,**m,p,q,x,y,n,k,a[1000001],b[1000001],s,l,o,e,f;
char **d;char c;
ll _pow(ll a,ll b){ll r=1;while(b){if(b%2){r*=a;}a*=a;b/=2;}return r;}ll _mod(ll a, ll m){a=a%m;while(a<0){a+=m;}return a;}ll gcd(ll a, ll b){if(b==0){return a;}return gcd(b, a%b);}
void fail(){printf("NO\n");exit(0);}
int main(){
    memset(a,0,sizeof(a));
    memset(b,0,sizeof(b));
    scanf("%lld%lld%lld%lld",&n,&k,&x,&y);
    d=(char **)malloc(n*sizeof(char *));
    for(l=0;l<n;l++){d[l]=(char *)malloc(k*sizeof(char));}
    w=(int *)malloc(n*sizeof(int));
    i=(int **)malloc(n*sizeof(int *));
    for(l=0;l<n;l++){i[l]=(int *)malloc(k*sizeof(int));}
    m=(int **)malloc(n*sizeof(int *));
    for(l=0;l<n;l++){m[l]=(int *)malloc(k*sizeof(int));}
    for(l=0;l<n;l++){scanf("%s",d[l]);}
    for(l=0;l<n;l++){
        for(o=0;o<k;o++){
            if(d[l][o]=='#'){i[l][o]=-1;a[l]+=a[l-1];b[l]+=b[l-1];}
            else if(d[l][o]=='.'){i[l][o]=-2;a[l]+=a[l-1];b[l]+=b[l-1];}
            else if(d[l][o]=='>'){i[l][o]=1;a[l]+=a[l-1]+1;b[l]+=b[l-1]+o;}
            else if(d[l][o]=='<'){i[l][o]=-1;a[l]+=a[l-1]-1;b[l]+=b[l-1]-o;}
            else if(d[l][o]=='^'){i[l][o]=-2;a[l]+=a[l-1];b[l]+=b[l-1]+o;}
            else if(d[l][o]=='v'){i[l][o]=1;a[l]+=a[l-1]+1;b[l]+=b[l-1]-o;}
        }
    }
    for(l=0;l<n;l++){
        for(o=0;o<k;o++){
            if(i[l][o]==-1){
                for(e=l+1;e<n;e++){
                    if(a[e]-a[l-1]<=x&&b[e]-b[l-1]<=y){m[e][o]=1;}
                    if(a[e]-a[l]<=x&&b[e]-b[l]<=y){m[e][o]=1;}
                }
            }
            else if(i[l][o]==-2){
                for(e=l+1;e<n;e++){
                    if(a[e]-a[l]<=x&&b[e]-b[l]<=y){m[e][o]=1;}
                }
            }
        }
    }
    for(l=0;l<k;l++){
        for(o=0;o<n;o++){
            if(m[o][l]==1){p++;}
        }
    }
    printf("%d\n",p);
    return 0;
}