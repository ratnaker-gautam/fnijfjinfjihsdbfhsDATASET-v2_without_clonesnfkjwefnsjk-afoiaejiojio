//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265358979323846

typedef struct {
    double mass;           // Mass in kg
    double position[3];   // Position in space [x, y, z]
    double velocity[3];   // Velocity [vx, vy, vz]
} Planet;

void init_planet(Planet *p, double mass, double x, double y, double z) {
    p->mass = mass;
    p->position[0] = x;
    p->position[1] = y;
    p->position[2] = z;

    // Initialize velocity to zero
    p->velocity[0] = 0;
    p->velocity[1] = 0;
    p->velocity[2] = 0;
}

void print_planet(Planet *p) {
    printf("Planet mass: %.2e kg\n", p->mass);
    printf("Position: (%.2f, %.2f, %.2f)\n", p->position[0], p->position[1], p->position[2]);
    printf("Velocity: (%.2f, %.2f, %.2f)\n", p->velocity[0], p->velocity[1], p->velocity[2]);
}

double distance(Planet *p1, Planet *p2) {
    return sqrt(pow(p2->position[0] - p1->position[0], 2) +
                pow(p2->position[1] - p1->position[1], 2) +
                pow(p2->position[2] - p1->position[2], 2));
}

void update_velocity(Planet *p1, Planet *p2, double dt) {
    double d = distance(p1, p2);
    
    if (d != 0) {
        double force = (G * p1->mass * p2->mass) / (d * d);
        double fx = force * (p2->position[0] - p1->position[0]) / d;
        double fy = force * (p2->position[1] - p1->position[1]) / d;
        double fz = force * (p2->position[2] - p1->position[2]) / d;

        // Update the velocity vector of p1
        p1->velocity[0] += fx / p1->mass * dt;
        p1->velocity[1] += fy / p1->mass * dt;
        p1->velocity[2] += fz / p1->mass * dt;
    }
}

void update_position(Planet *p, double dt) {
    p->position[0] += p->velocity[0] * dt;
    p->position[1] += p->velocity[1] * dt;
    p->position[2] += p->velocity[2] * dt;
}

void simulate_gravity(Planet *planets, int count, double dt, int steps) {
    for (int i = 0; i < steps; i++) {
        for (int j = 0; j < count; j++) {
            for (int k = j + 1; k < count; k++) {
                update_velocity(&planets[j], &planets[k], dt);
            }
        }

        for (int j = 0; j < count; j++) {
            update_position(&planets[j], dt);
        }

        printf("Step %d:\n", i + 1);
        for (int j = 0; j < count; j++) {
            print_planet(&planets[j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    int count = 3; // Number of planets
    Planet planets[count];

    init_planet(&planets[0], 5.972e24, 0, 0, 0); // Earth
    init_planet(&planets[1], 7.348e22, 384400000, 0, 0); // Moon
    init_planet(&planets[2], 1.989e30, 1.496e11, 0, 0); // Sun

    double dt = 86400; // One day in seconds
    int steps = 5; // Number of simulation steps

    simulate_gravity(planets, count, dt, steps);

    return 0;
}