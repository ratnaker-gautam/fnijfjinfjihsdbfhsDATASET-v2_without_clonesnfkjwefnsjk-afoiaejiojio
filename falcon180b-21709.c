//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Planet structure
typedef struct {
    double x, y, vx, vy, ax, ay; // Position, velocity, and acceleration
    double m; // Mass
} Planet;

// Create a planet
Planet create_planet(double x, double y, double m) {
    Planet p;
    p.x = x;
    p.y = y;
    p.vx = 0;
    p.vy = 0;
    p.ax = 0;
    p.ay = 0;
    p.m = m;
    return p;
}

// Update planet position and velocity
void update_planet(Planet* p, double dt) {
    p->vx += p->ax * dt;
    p->vy += p->ay * dt;
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

// Calculate gravitational force between two planets
void gravity(Planet* p1, Planet* p2, double dt) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx*dx + dy*dy);
    double f = G * p1->m * p2->m / (r*r);
    double ax = f * dx / r;
    double ay = f * dy / r;
    p1->ax -= ax;
    p1->ay -= ay;
    p2->ax += ax;
    p2->ay += ay;
}

// Main function
int main() {
    srand(time(NULL));

    // Create planets
    Planet earth = create_planet(0, 0, 5.972e24);
    Planet moon = create_planet(384400, 0, 7.3477e22);

    // Initialize simulation
    double dt = 0.01;
    int steps = 10000;

    // Run simulation
    for (int i = 0; i < steps; i++) {
        update_planet(&earth, dt);
        update_planet(&moon, dt);
        gravity(&earth, &moon, dt);
    }

    // Print final positions
    printf("Earth position: (%f, %f)\n", earth.x, earth.y);
    printf("Moon position: (%f, %f)\n", moon.x, moon.y);

    return 0;
}