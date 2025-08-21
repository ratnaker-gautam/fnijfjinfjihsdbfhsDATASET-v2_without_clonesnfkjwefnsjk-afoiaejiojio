//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define T 10
#define N 10000
#define L 10
#define m 1
#define dt 0.001
#define pi 3.14159265358979323846

double x[N], y[N], vx[N], vy[N], ax[N], ay[N];
double m_tot = 0;
double r[N];

void init() {
    int i;
    for (i = 0; i < N; i++) {
        x[i] = (double)i / (double)N * L;
        y[i] = 0;
        vx[i] = 0;
        vy[i] = 0;
        ax[i] = 0;
        ay[i] = 0;
        r[i] = sqrt(pow(x[i], 2) + pow(y[i], 2));
        m_tot += m;
    }
}

void force(int i) {
    int j;
    double r_ij;
    for (j = 0; j < N; j++) {
        if (i!= j) {
            r_ij = sqrt(pow(x[i] - x[j], 2) + pow(y[i] - y[j], 2));
            ax[i] -= G * m * x[j] / pow(r_ij, 3);
            ay[i] -= G * m * y[j] / pow(r_ij, 3);
        }
    }
}

void update() {
    int i;
    for (i = 0; i < N; i++) {
        vx[i] += ax[i] * dt;
        vy[i] += ay[i] * dt;
        x[i] += vx[i] * dt;
        y[i] += vy[i] * dt;
    }
}

void print() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%.6f %.6f\n", x[i], y[i]);
    }
}

int main() {
    int i;
    srand(time(NULL));
    init();
    for (i = 0; i < T; i++) {
        force(0);
        update();
        print();
    }
    return 0;
}