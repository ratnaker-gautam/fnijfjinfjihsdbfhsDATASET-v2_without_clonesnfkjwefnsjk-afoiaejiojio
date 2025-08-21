//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define dt 0.01

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} planet;

planet planets[] = {
    {1e24, 0, 0, 0, 0, 0, 0},
    {5e24, 1e11, 0, 0, 0, 1e3, 0},
    {1e25, -1e11, 0, 0, 0, -1e3, 0},
    {1e26, 0, 0, 1e11, 0, 0, 1e3},
    {1e26, 0, 0, -1e11, 0, 0, -1e3},
};

int main() {
    int n = sizeof(planets) / sizeof(planet);
    double t = 0;
    
    while (1) {
        for (int i = 0; i < n; ++i) {
            double ax = 0, ay = 0, az = 0;
            for (int j = 0; j < n; ++j) {
                if (i == j)
                    continue;
                
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double dz = planets[j].z - planets[i].z;
                
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double force = G * planets[i].mass * planets[j].mass / (r*r);
                
                ax += force * dx / r;
                ay += force * dy / r;
                az += force * dz / r;
            }
            
            planets[i].vx += ax * dt;
            planets[i].vy += ay * dt;
            planets[i].vz += az * dt;
        }
        
        for (int i = 0; i < n; ++i) {
            planets[i].x += planets[i].vx * dt;
            planets[i].y += planets[i].vy * dt;
            planets[i].z += planets[i].vz * dt;
        }
        
        t += dt;
        
        printf("%f\n", t);
        for (int i = 0; i < n; ++i)
            printf("%f %f %f\n", planets[i].x, planets[i].y, planets[i].z);
        
        putchar('\n');
    }
    
    return 0;
}