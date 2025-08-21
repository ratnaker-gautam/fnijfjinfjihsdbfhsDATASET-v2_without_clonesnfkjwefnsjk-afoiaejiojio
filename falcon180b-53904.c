//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 2000
#define L 100
#define dt 0.01
#define m 1.0
#define k 100.0
#define T 0.1

double x[N], v[N], f[N], r[N];
double pi = 4.0*atan(1.0);

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = (double)i/N*L;
        v[i] = 0.0;
        f[i] = 0.0;
        r[i] = 0.0;
    }
    for (i = 1; i < N-1; i++) {
        v[i] = sqrt(k*T/(m*pi));
    }
}

void force() {
    int i;
    for (i = 1; i < N-1; i++) {
        f[i] = -k*(x[i+1]-x[i])/L;
    }
}

void update() {
    int i;
    for (i = 1; i < N-1; i++) {
        v[i] += f[i]*dt;
        r[i] = v[i]*dt;
        x[i] += r[i];
    }
    for (i = 0; i < N; i++) {
        if (x[i] > L) {
            x[i] = 0.0;
            v[i] = 0.0;
        }
    }
}

void print() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%f %f\n", x[i], v[i]);
    }
}

int main() {
    srand(time(NULL));
    init();
    while (1) {
        force();
        update();
        print();
    }
    return 0;
}