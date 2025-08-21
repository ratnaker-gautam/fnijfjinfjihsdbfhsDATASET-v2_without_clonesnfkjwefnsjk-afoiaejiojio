//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 100
#define dt 0.01
#define pi 3.14159265358979323846
#define g 9.81

double x[N], y[N], vx[N], vy[N], ax[N], ay[N];
double m[N], r[N];

void init()
{
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        m[i] = rand() % 1000 + 1;
        r[i] = rand() % 50 + 1;
        x[i] = rand() % 800 + 1;
        y[i] = rand() % 600 + 1;
        vx[i] = (rand() % 10 - 5) * dt;
        vy[i] = (rand() % 10 - 5) * dt;
    }
}

void calc_acceleration()
{
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            double dx = x[i] - x[j];
            double dy = y[i] - y[j];
            double r2 = pow(dx, 2) + pow(dy, 2);
            double F = -m[i] * m[j] * g / pow(r2, 2);
            double ax_ij = F * dx / r2;
            double ay_ij = F * dy / r2;
            ax[i] += ax_ij;
            ay[i] += ay_ij;
        }
    }
}

void update_position()
{
    for (int i = 0; i < N; i++) {
        x[i] += vx[i] * dt + 0.5 * ax[i] * pow(dt, 2);
        y[i] += vy[i] * dt + 0.5 * ay[i] * pow(dt, 2);
        vx[i] += ax[i] * dt;
        vy[i] += ay[i] * dt;
    }
}

void draw()
{
    system("clear");
    for (int i = 0; i < N; i++) {
        printf("%.2f %.2f\n", x[i], y[i]);
    }
}

int main()
{
    init();
    while (1) {
        calc_acceleration();
        update_position();
        draw();
        usleep(10000);
    }
    return 0;
}