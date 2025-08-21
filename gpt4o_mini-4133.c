//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: minimalist
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational constant

typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    double mass; // Mass
} Planet;

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void compute_gravity(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return; // Avoid division by zero

    double force = G * p1->mass * p2->mass / (distance * distance);
    double fx = force * (dx / distance);
    double fy = force * (dy / distance);
    
    // Update velocities
    p1->vx += fx / p1->mass;
    p1->vy += fy / p1->mass;
    p2->vx -= fx / p2->mass;
    p2->vy -= fy / p2->mass;
}

void print_planet(const Planet *p) {
    printf("Position: (%.2f, %.2f) Velocity: (%.2f, %.2f) Mass: %.2e\n", 
            p->x, p->y, p->vx, p->vy, p->mass);
}

int main() {
    double dt = 1.0; // Time step in seconds
    int steps = 1000; // Number of simulation steps

    // Create planets
    Planet earth = {0, 0, 0, 0, 5.972e24}; // Earth's position at origin
    Planet moon = {384400000, 0, 0, 1022, 7.342e22}; // Initial position and speed

    for (int i = 0; i < steps; i++) {
        compute_gravity(&earth, &moon);
        update_position(&earth, dt);
        update_position(&moon, dt);
        
        if (i % 100 == 0) { // Print every 100 steps
            printf("Step %d:\n", i);
            print_planet(&earth);
            print_planet(&moon);
            printf("--------------------\n");
        }
    }

    return 0;
}