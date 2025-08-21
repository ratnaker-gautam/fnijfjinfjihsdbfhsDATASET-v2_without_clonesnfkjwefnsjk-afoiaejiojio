//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define L 10.0
#define dt 0.01
#define m 1.0
#define k 100.0
#define T 1.0

double x[N], v[N], f[N];

void init() {
    int i;
    for(i=0; i<N; i++) {
        x[i] = (double)i*L/N;
        v[i] = 0.0;
        f[i] = 0.0;
    }
}

void force(int i) {
    int j;
    double dx;
    for(j=0; j<N; j++) {
        dx = x[j] - x[i];
        if(dx < L) {
            f[i] += k*(dx - 0.5*dx*dx);
        }
    }
}

void verlet() {
    int i;
    double dx, dv;
    for(i=0; i<N; i++) {
        dx = x[i] - x[i-1];
        dv = v[i] - v[i-1];
        v[i] += dt*dv + dt*dt*f[i]/m;
        x[i] += dt*v[i];
    }
}

void boundary() {
    int i;
    for(i=0; i<N; i++) {
        if(x[i] < 0.0) {
            x[i] = L - x[i];
            v[i] = -v[i];
        } else if(x[i] > L) {
            x[i] = 0.0;
            v[i] = -v[i];
        }
    }
}

void print() {
    int i;
    for(i=0; i<N; i++) {
        printf("%f %f %f\n", x[i], v[i], f[i]);
    }
}

int main() {
    int i, j, n;
    double t = 0.0;

    srand(time(NULL));
    init();

    while(t < T) {
        verlet();
        boundary();
        t += dt;
        printf("t = %f\n", t);
    }

    return 0;
}