//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000 // number of particles
#define L 100.0 // length of the box
#define T 100.0 // temperature
#define DT 0.01 // time step
#define D 0.1 // diameter of the particles
#define M 1.0 // mass of the particles
#define G 6.674e-11 // gravitational constant
#define PI 3.14159265358979323846 // value of pi

// initialize the positions and velocities of the particles
void init(double *x, double *v)
{
    int i;
    for (i = 0; i < N; i++) {
        x[i] = (double) rand() / RAND_MAX * L; // random position
        v[i] = (double) rand() / RAND_MAX * sqrt(T / M); // random velocity
    }
}

// calculate the forces between the particles
void forces(double *x, double *v, double *f)
{
    int i, j;
    double dx, dy, dz, r, r2, r6;
    
    for (i = 0; i < N; i++) {
        f[i*3] = 0.0;
        f[i*3+1] = 0.0;
        f[i*3+2] = 0.0;
    }
    
    for (i = 0; i < N; i++) {
        for (j = i+1; j < N; j++) {
            dx = x[j] - x[i];
            dy = x[j*N+1] - x[i*N+1];
            dz = x[j*N+2] - x[i*N+2];
            r = sqrt(dx*dx + dy*dy + dz*dz);
            r2 = r*r;
            r6 = r2*r2*r2;
            
            f[i*3] -= G * M * dx / r2;
            f[i*3+1] -= G * M * dy / r2;
            f[i*3+2] -= G * M * dz / r2;
            
            f[j*3] += G * M * dx / r2;
            f[j*3+1] += G * M * dy / r2;
            f[j*3+2] += G * M * dz / r2;
        }
    }
}

// update the positions and velocities of the particles
void update(double *x, double *v, double *a, double dt)
{
    int i;
    for (i = 0; i < N; i++) {
        x[i] += v[i] * dt;
        v[i] += a[i] * dt;
    }
}

// output the current state of the simulation
void output(double *x)
{
    int i;
    for (i = 0; i < N; i++) {
        printf("%f %f %f\n", x[i], x[i*N+1], x[i*N+2]);
    }
}

int main()
{
    srand(time(NULL));
    double x[N], v[N], a[N], f[N*3];
    init(x, v);
    
    while (1) {
        forces(x, v, f);
        update(x, v, a, DT);
        output(x);
    }
    
    return 0;
}