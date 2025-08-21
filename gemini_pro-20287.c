//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

void update_velocity(Planet *p, Planet *other, double dt) {
    double dx = other->x - p->x;
    double dy = other->y - p->y;
    double r = sqrt(dx * dx + dy * dy);
    double force = G * p->mass * other->mass / (r * r);
    double ax = force * dx / r;
    double ay = force * dy / r;
    p->vx += ax * dt;
    p->vy += ay * dt;
}

int main() {
    // Initialize planets
    Planet planets[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0},  // Sun
        {0.000003003, 0.3871, 0.0, 0.0, 12.44}, // Mercury
        {0.000048685, 0.7233, 0.0, 0.0, 24.06}, // Venus
        {0.000597219, 1.0000, 0.0, 0.0, 29.78}, // Earth
        {0.000018982, 1.5237, 0.0, 0.0, 24.52}, // Mars
        {0.000954792, 5.2028, 0.0, 0.0, 13.06}, // Jupiter
        {0.000285886, 9.5370, 0.0, 0.0, 9.69},  // Saturn
        {0.000051513, 19.1914, 0.0, 0.0, 6.83},  // Uranus
        {0.000008683, 30.0689, 0.0, 0.0, 5.43}  // Neptune
    };

    // Time step
    double dt = 86400.0; // 1 day

    // Simulation time
    double t = 0.0;

    // Run simulation
    while (t < 100.0) {
        // Update positions
        for (int i = 0; i < 9; i++) {
            update_position(&planets[i], dt);
        }

        // Update velocities
        for (int i = 0; i < 9; i++) {
            for (int j = i + 1; j < 9; j++) {
                update_velocity(&planets[i], &planets[j], dt);
            }
        }

        // Print positions
        printf("%f\n", t);
        for (int i = 0; i < 9; i++) {
            printf("%f %f\n", planets[i].x, planets[i].y);
        }

        // Update time
        t += dt;
    }

    return 0;
}