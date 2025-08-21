//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define N 1024
#define Fs 44100
#define Fc 440
#define Ts 1/Fs
#define T60 0.03
#define T60_s 0.03/Fs

double h[N];
double x[N];
double y[N];
double A;
double alpha;
double beta;
double fc;
double fs;
double t60;
double t60_s;

void init_filter(){
    A = pow(10, 3.0/20.0);
    alpha = 2*PI*fc*Ts;
    beta = 2*PI*fc*Ts - PI;
    fc = Fc/Fs;
    fs = Fs;
    t60 = T60;
    t60_s = T60_s;
    for(int i=0; i<N; i++){
        h[i] = 0;
    }
    for(int i=0; i<N; i++){
        double w = 2*PI*i/N;
        double cos_w = cos(w);
        double sin_w = sin(w);
        h[i] = A*cos_w*(1-cos(w)) + A*sin_w*sin(w);
    }
}

void process_filter(){
    for(int i=0; i<N; i++){
        x[i] = y[i];
        y[i] = h[i]*x[i] + h[N-1-i]*x[N-1-i];
    }
}

void main(){
    init_filter();
    int count = 0;
    while(1){
        for(int i=0; i<N; i++){
            x[i] = 0;
        }
        x[0] = 1;
        process_filter();
        for(int i=0; i<N; i++){
            printf("%f ", y[i]);
        }
        printf("\n");
        count++;
        if(count == 44100){
            break;
        }
    }
}