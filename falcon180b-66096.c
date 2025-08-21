//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11
#define N 1000
#define dt 0.01
#define h (dt/2)
#define L 1.0

double x[N], y[N], vx[N], vy[N], ax[N], ay[N], m[N];

void init() {
    srand(time(NULL));
    for(int i=0; i<N; i++) {
        x[i] = (double)rand()/RAND_MAX*L;
        y[i] = (double)rand()/RAND_MAX*L;
        vx[i] = (double)rand()/RAND_MAX*0.1-0.05;
        vy[i] = (double)rand()/RAND_MAX*0.1-0.05;
        m[i] = (double)rand()/RAND_MAX*0.1+0.01;
    }
}

void verlet() {
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            double r = sqrt(pow(x[i]-x[j],2)+pow(y[i]-y[j],2));
            if(r<L) {
                double nx = x[j]-x[i];
                double ny = y[j]-y[i];
                double r2 = pow(r,2);
                ax[i] -= G*m[j]*nx/pow(r2+0.01,1.5);
                ay[i] -= G*m[j]*ny/pow(r2+0.01,1.5);
            }
        }
    }
    for(int i=0; i<N; i++) {
        x[i] += vx[i]*dt + 0.5*ax[i]*dt*dt;
        y[i] += vy[i]*dt + 0.5*ay[i]*dt*dt;
        vx[i] += ax[i]*dt;
        vy[i] += ay[i]*dt;
    }
}

void draw() {
    for(int i=0; i<N; i++) {
        printf("%.2f %.2f\n", x[i], y[i]);
    }
}

int main() {
    init();
    while(1) {
        verlet();
        draw();
        usleep(100000);
    }
    return 0;
}