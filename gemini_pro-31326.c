//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11   // Gravitational constant
#define DT 1.0         // Time step

// Planet structure
typedef struct {
    double m;       // Mass
    double x, y;    // Position
    double vx, vy;  // Velocity
    double fx, fy;  // Force
} Planet;

// Calculate the force between two planets
void calc_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx*dx + dy*dy);
    double f = G * p1->m * p2->m / (r*r);
    p1->fx += f * dx / r;
    p1->fy += f * dy / r;
    p2->fx -= f * dx / r;
    p2->fy -= f * dy / r;
}

// Update the velocity and position of a planet
void update_planet(Planet *p) {
    p->vx += p->fx * DT / p->m;
    p->vy += p->fy * DT / p->m;
    p->x += p->vx * DT;
    p->y += p->vy * DT;
}

// Main function
int main() {
    // Create the planets
    Planet p1 = {1e24, 0, 0, 0, 0, 0, 0};
    Planet p2 = {1e24, 1e11, 0, 0, 0, 0, 0};

    // Simulate the gravity for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        // Calculate the force between the planets
        calc_force(&p1, &p2);

        // Update the velocity and position of the planets
        update_planet(&p1);
        update_planet(&p2);

        // Print the positions of the planets
        printf("%lf %lf %lf %lf\n", p1.x, p1.y, p2.x, p2.y);
    }

    return 0;
}