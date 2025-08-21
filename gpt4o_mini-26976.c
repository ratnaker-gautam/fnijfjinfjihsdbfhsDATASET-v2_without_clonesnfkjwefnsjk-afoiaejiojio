//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: introspective
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.1 // seconds

typedef struct {
    double x, y; // Position coordinates
    double vx, vy; // Velocity components
    double mass; // Mass
} Planet;

void initialize_planet(Planet *p, double x, double y, double vx, double vy, double mass) {
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->mass = mass;
}

double distance(Planet *p1, Planet *p2) {
    return sqrt(pow(p2->x - p1->x, 2) + pow(p2->y - p1->y, 2));
}

void update_velocity(Planet *p1, Planet *p2) {
    double dist = distance(p1, p2);
    if (dist == 0) return; // Prevent division by zero
    double force = (G * p1->mass * p2->mass) / (dist * dist);
    double fx = force * (p2->x - p1->x) / dist;
    double fy = force * (p2->y - p1->y) / dist;

    // Update velocities based on force
    p1->vx += fx / p1->mass * TIME_STEP;
    p1->vy += fy / p1->mass * TIME_STEP;
}

void update_position(Planet *p) {
    // Update position based on current velocity
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
}

void print_planet_state(Planet *p) {
    printf("Planet at (%.2f, %.2f) with velocity (%.2f, %.2f) and mass %.2f\n", p->x, p->y, p->vx, p->vy, p->mass);
}

int main(void) {
    // Set up two planets for simulation
    Planet earth, moon;

    initialize_planet(&earth, 0.0, 0.0, 0.0, 0.0, 5.972e24); // Earth
    initialize_planet(&moon, 384400000.0, 0.0, 0.0, 1022.0, 7.34767309e22); // Moon, positioned at 384400 km

    for (int t = 0; t < 600; t++) { // Simulate for 600 time steps (60 seconds)
        // Update the moon's velocity influenced by Earth's gravity
        update_velocity(&earth, &moon);
        update_velocity(&moon, &earth);

        // Update the positions of both planets
        update_position(&earth);
        update_position(&moon);

        // Print current state of planets
        print_planet_state(&earth);
        print_planet_state(&moon);

        // Sleep to visualize simulation in real time (optional, remove if not needed)
        usleep(100000); // Sleep for 100 ms
    }

    return 0;
}