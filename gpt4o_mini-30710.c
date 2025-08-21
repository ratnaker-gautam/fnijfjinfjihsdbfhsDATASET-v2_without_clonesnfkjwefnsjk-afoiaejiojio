//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIMESTEP 1 // seconds
#define MAX_BODIES 100

typedef struct {
    double mass; // in kg
    double x;    // x position in meters
    double y;    // y position in meters
    double vx;   // x velocity in m/s
    double vy;   // y velocity in m/s
} Body;

int num_bodies = 0;
Body bodies[MAX_BODIES];

void add_body(double mass, double x, double y, double vx, double vy) {
    if (num_bodies < MAX_BODIES) {
        bodies[num_bodies].mass = mass;
        bodies[num_bodies].x = x;
        bodies[num_bodies].y = y;
        bodies[num_bodies].vx = vx;
        bodies[num_bodies].vy = vy;
        num_bodies++;
    } else {
        printf("Cannot add more bodies!\n");
    }
}

void calculate_gravity() {
    // Apply gravitational forces between bodies
    for (int i = 0; i < num_bodies; i++) {
        double fx = 0;
        double fy = 0;

        for (int j = 0; j < num_bodies; j++) {
            if (i != j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double distance_squared = dx * dx + dy * dy;
                double force = (G * bodies[i].mass * bodies[j].mass) / distance_squared;

                fx += force * (dx / sqrt(distance_squared)); // X component
                fy += force * (dy / sqrt(distance_squared)); // Y component
            }
        }

        // Update velocities based on the net forces
        bodies[i].vx += (fx / bodies[i].mass) * TIMESTEP;
        bodies[i].vy += (fy / bodies[i].mass) * TIMESTEP;
    }
}

void update_positions() {
    // Update positions using the current velocity
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * TIMESTEP;
        bodies[i].y += bodies[i].vy * TIMESTEP;
    }
}

void print_bodies() {
    printf("Bodies:\n");
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d: Mass: %.2e kg, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
               i, bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
}

int main() {
    // Example: Placing a sun and a planet
    add_body(1.989e30, 0.0, 0.0, 0.0, 0.0); // Sun
    add_body(5.972e24, 1.496e11, 0.0, 0.0, 29780.0); // Earth

    // Simulate for a certain number of steps
    for (int step = 0; step < 1000; step++) {
        printf("Step %d:\n", step);
        calculate_gravity();
        update_positions();
        print_bodies();
    }

    return 0;
}