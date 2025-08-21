//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cryptic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define G 6.67430e-11  // Gravitational constant
#define TIME_STEP 1    // Simulation time step in seconds

typedef struct {
    double mass;      // Mass of the planet
    double radius;    // Radius of the planet
    double x;         // X position in space
    double y;         // Y position in space
    double vx;        // Velocity in X direction
    double vy;        // Velocity in Y direction
} Planet;

void updateVelocity(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dist = sqrt(dx * dx + dy * dy);
    
    if (dist == 0) return; // Prevent division by zero

    double force = G * (p1->mass * p2->mass) / (dist * dist);
    double fx = force * (dx / dist); // Force in x direction
    double fy = force * (dy / dist); // Force in y direction

    // Update velocities
    p1->vx += fx / p1->mass * TIME_STEP;
    p1->vy += fy / p1->mass * TIME_STEP;
    p2->vx -= fx / p2->mass * TIME_STEP; // Action-reaction
    p2->vy -= fy / p2->mass * TIME_STEP; // Action-reaction
}

void updatePosition(Planet *p) {
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;
}

void display(const Planet *p1, const Planet *p2) {
    printf("Planet 1: Position(%.2lf, %.2lf), Velocity(%.2lf, %.2lf)\n", p1->x, p1->y, p1->vx, p1->vy);
    printf("Planet 2: Position(%.2lf, %.2lf), Velocity(%.2lf, %.2lf)\n", p2->x, p2->y, p2->vx, p2->vy);
    printf("---------------------------------------------------\n");
}

int main() {
    Planet p1 = {5.972e24, 6371e3, 0, 0, 0, 0};      // Earth-like planet
    Planet p2 = {7.348e22, 1737e3, 384400e3, 0, 0, 1000}; // Moon-like planet

    for (int i = 0; i < 100; ++i) {  // Run 100 iterations
        display(&p1, &p2);
        updateVelocity(&p1, &p2);
        updatePosition(&p1);
        updatePosition(&p2);
        usleep(100000); // Sleep for a short period for visibility
    }

    return 0;
}