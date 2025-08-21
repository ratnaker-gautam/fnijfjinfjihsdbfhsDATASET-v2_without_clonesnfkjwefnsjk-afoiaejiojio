//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define PI 3.14159265359

// Structure for a planet
struct Planet {
    double x, y, z, vx, vy, vz, mass;
};

// Function to calculate force between two planets
void calculate_force(struct Planet *p1, struct Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->mass * p2->mass / (r*r);
    p1->vx -= dx * f;
    p1->vy -= dy * f;
    p1->vz -= dz * f;
    p2->vx += dx * f;
    p2->vy += dy * f;
    p2->vz += dz * f;
}

// Function to update position and velocity of a planet
void update_planet(struct Planet *p) {
    p->x += p->vx;
    p->y += p->vy;
    p->z += p->vz;
}

// Function to print a planet
void print_planet(struct Planet *p) {
    printf("Planet at (%lf, %lf, %lf) with mass %lf\n", p->x, p->y, p->z, p->mass);
}

// Main function
int main() {
    // Initialize planets
    struct Planet earth = {0, 0, 0, 0, 0, 0, 5.972e24};
    struct Planet moon = {384400, 0, 0, 0, 0, 0, 7.347e22};
    struct Planet mars = {227900000, 0, 0, 0, 0, 0, 6.39e23};

    // Simulate gravity
    for (int i = 0; i < 10000; i++) {
        calculate_force(&earth, &moon);
        calculate_force(&earth, &mars);
        calculate_force(&moon, &earth);
        calculate_force(&moon, &mars);
        calculate_force(&mars, &earth);
        calculate_force(&mars, &moon);
        update_planet(&earth);
        update_planet(&moon);
        update_planet(&mars);
    }

    // Print final positions of planets
    print_planet(&earth);
    print_planet(&moon);
    print_planet(&mars);

    return 0;
}