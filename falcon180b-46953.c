//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational Constant

// Structure for a planet
typedef struct {
    double x, y, z; // Position
    double vx, vy, vz; // Velocity
    double mx, my, mz; // Mass
} Planet;

// Function to calculate gravitational force between two planets
void gravity(Planet a, Planet b, double dt) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double dz = b.z - a.z;

    double r = sqrt(dx*dx + dy*dy + dz*dz);

    double fx = -G*a.mx*b.mx*dx/pow(r, 3);
    double fy = -G*a.my*b.my*dy/pow(r, 3);
    double fz = -G*a.mz*b.mz*dz/pow(r, 3);

    a.vx += fx*dt;
    a.vy += fy*dt;
    a.vz += fz*dt;

    b.vx -= fx*dt;
    b.vy -= fy*dt;
    b.vz -= fz*dt;
}

// Function to update position and velocity of a planet
void update(Planet p, double dt) {
    p.x += p.vx*dt;
    p.y += p.vy*dt;
    p.z += p.vz*dt;
}

int main() {
    int n;
    printf("Enter the number of planets: ");
    scanf("%d", &n);

    Planet *planets = (Planet*) malloc(n*sizeof(Planet));

    for(int i=0; i<n; i++) {
        printf("Enter the initial position and velocity of planet %d:\n", i+1);
        printf("x y z vx vy vz\n");
        scanf("%lf %lf %lf %lf %lf %lf", &planets[i].x, &planets[i].y, &planets[i].z, &planets[i].vx, &planets[i].vy, &planets[i].vz);
        planets[i].mx = 1; // Assume all planets have the same mass
    }

    double dt = 0.01; // Time step

    while(1) {
        for(int i=0; i<n; i++) {
            for(int j=i+1; j<n; j++) {
                gravity(planets[i], planets[j], dt);
            }
            update(planets[i], dt);
        }

        for(int i=0; i<n; i++) {
            printf("Planet %d: (%lf, %lf, %lf) v: (%lf, %lf, %lf)\n", i+1, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}