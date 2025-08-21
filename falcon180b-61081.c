//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Alan Turing
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define N 100
#define n 10
#define p 0.5
#define r 0.1

int main(){
    int i,j,k,l,count=0;
    float x,y,z;
    int a[N],b[N];
    int alien_invasion=0;
    int human_survival=0;
    srand(time(NULL));

    for(i=0;i<N;i++){
        a[i]=0;
        b[i]=0;
    }

    for(i=0;i<n;i++){
        for(j=0;j<N;j++){
            x=rand()%100;
            if(x<=p){
                a[j]=1;
            }
        }
    }

    for(i=0;i<N;i++){
        if(a[i]==1){
            count++;
        }
    }

    printf("\nNumber of planets with alien life = %d",count);

    for(i=0;i<N;i++){
        if(a[i]==1){
            for(j=0;j<n;j++){
                x=rand()%100;
                if(x<=r){
                    b[i]++;
                }
            }
        }
    }

    for(i=0;i<N;i++){
        if(b[i]==0){
            human_survival++;
        }
    }

    printf("\nNumber of planets with human survival = %d",human_survival);

    return 0;
}