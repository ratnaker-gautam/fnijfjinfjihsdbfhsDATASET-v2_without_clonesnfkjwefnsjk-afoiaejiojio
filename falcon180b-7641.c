//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000
#define dt 0.001
#define dx 1.0/N

double x[N], v[N], f[N];

void init(){
    for(int i=0; i<N; i++){
        x[i] = i*dx;
        v[i] = 0.0;
        f[i] = 0.0;
    }
}

void bcs(){
    for(int i=0; i<N; i++){
        if(i==0){
            v[i] = 0.0;
        }
        else{
            v[i] = v[i-1];
        }
    }
}

void rk4(){
    for(int i=0; i<N; i++){
        f[i] = -v[i];
    }
    for(int n=0; n<4; n++){
        for(int i=1; i<N-1; i++){
            double k1 = dt*f[i];
            double k2 = dt*f[i+1];
            double k3 = dt*f[i+2];
            double k4 = dt*f[i+3];
            v[i] += (k1 + 2.0*k2 + 2.0*k3 + k4)/6.0;
        }
        bcs();
    }
}

void output(){
    for(int i=0; i<N; i++){
        printf("%.6f %.6f\n", x[i], v[i]);
    }
}

int main(){
    init();
    for(int n=0; n<100; n++){
        rk4();
        output();
    }
    return 0;
}