//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11
#define PI 3.14159265358979323846

#define N 1000
#define dt 0.01

double x[N], y[N], z[N];
double vx[N], vy[N], vz[N];
double ax[N], ay[N], az[N];
double m[N];

void init() {
    for (int i = 0; i < N; i++) {
        m[i] = rand() % 1000;
        x[i] = rand() % 1000;
        y[i] = rand() % 1000;
        z[i] = rand() % 1000;
        vx[i] = (rand() % 1000) - 500;
        vy[i] = (rand() % 1000) - 500;
        vz[i] = (rand() % 1000) - 500;
    }
}

void calc_acceleration() {
    for (int i = 0; i < N; i++) {
        ax[i] = ay[i] = az[i] = 0;
        for (int j = 0; j < N; j++) {
            double dx = x[j] - x[i];
            double dy = y[j] - y[i];
            double dz = z[j] - z[i];
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            if (r > 0) {
                double f = G * m[j] * m[i] / (r*r);
                ax[i] += f*dx/r;
                ay[i] += f*dy/r;
                az[i] += f*dz/r;
            }
        }
    }
}

void update_velocity() {
    for (int i = 0; i < N; i++) {
        vx[i] += ax[i]*dt;
        vy[i] += ay[i]*dt;
        vz[i] += az[i]*dt;
    }
}

void update_position() {
    for (int i = 0; i < N; i++) {
        x[i] += vx[i]*dt;
        y[i] += vy[i]*dt;
        z[i] += vz[i]*dt;
    }
}

void print_system() {
    for (int i = 0; i < N; i++) {
        printf("%d %f %f %f %f\n", m[i], x[i], y[i], z[i], sqrt(vx[i]*vx[i] + vy[i]*vy[i] + vz[i]*vz[i]));
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        calc_acceleration();
        update_velocity();
        update_position();
        print_system();
    }

    return 0;
}