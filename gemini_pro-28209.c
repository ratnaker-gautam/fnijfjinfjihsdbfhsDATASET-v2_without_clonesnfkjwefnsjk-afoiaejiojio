//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.67408e-11  

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Body;

Body bodies[] = {
    { 1.989e30, 0, 0, 0, 0, 0, 0 },  
    { 3.302e23, 5.79e10, 0, 0, 0, 12.44e3, 0 }, 
    { 4.869e24, 1.082e11, 0, 0, 0, 10.22e3, 0 },  
    { 5.972e24, 1.521e11, 0, 0, 0, 29.78e3, 0 },  
    { 8.683e25, 2.279e11, 0, 0, 0, 13.07e3, 0 },   
    { 1.083e28, 7.46e11, 0, 0, 0, 9.69e3, 0 },   
    { 1.510e28, 1.433e12, 0, 0, 0, 6.81e3, 0 }, 
    { 2.532e27, 2.872e12, 0, 0, 0, 5.43e3, 0 }, 
};

int main() {
    double dt = 3600;  
    int nsteps = 10000;

    for (int i = 0; i < nsteps; i++) {
        for (int j = 0; j < 8; j++) {
            double ax = 0, ay = 0, az = 0;
            for (int k = 0; k < 8; k++) {
                if (j == k) continue;
                double dx = bodies[k].x - bodies[j].x;
                double dy = bodies[k].y - bodies[j].y;
                double dz = bodies[k].z - bodies[j].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * bodies[j].mass * bodies[k].mass / (r * r);
                ax += f * dx / r;
                ay += f * dy / r;
                az += f * dz / r;
            }
            bodies[j].vx += ax * dt;
            bodies[j].vy += ay * dt;
            bodies[j].vz += az * dt;
        }

        for (int j = 0; j < 8; j++) {
            bodies[j].x += bodies[j].vx * dt;
            bodies[j].y += bodies[j].vy * dt;
            bodies[j].z += bodies[j].vz * dt;
        }
    }

    for (int j = 0; j < 8; j++) {
        printf("%d,%.5e,%.5e,%.5e\n", j, bodies[j].x, bodies[j].y, bodies[j].z);
    }

    return 0;
}