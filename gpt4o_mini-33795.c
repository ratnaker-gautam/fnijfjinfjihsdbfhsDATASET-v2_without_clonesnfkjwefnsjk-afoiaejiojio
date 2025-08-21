//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1.0 // Time step for simulation
#define NUM_BODIES 5  // Number of celestial bodies

typedef struct {
    char name[20];
    double mass;       // Mass in kg
    double x;          // Position x in meters
    double y;          // Position y in meters
    double vx;         // Velocity x in m/s
    double vy;         // Velocity y in m/s
} Body;

void update_velocity(Body *a, Body *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Prevent division by zero

    // Gravitational force calculation
    double force = (G * a->mass * b->mass) / (distance * distance);
    double ax = force / a->mass;
    double ay = force / a->mass;

    // Update velocities
    a->vx += ax * (dx / distance) * TIME_STEP;
    a->vy += ay * (dy / distance) * TIME_STEP;
}

void update_position(Body *body) {
    body->x += body->vx * TIME_STEP;
    body->y += body->vy * TIME_STEP;
}

void simulate(Body *bodies) {
    for (int t = 0; t < 10; t++) { // Run for 10 time steps
        for (int i = 0; i < NUM_BODIES; i++) {
            for (int j = 0; j < NUM_BODIES; j++) {
                if (i != j) {
                    update_velocity(&bodies[i], &bodies[j]);
                }
            }
        }

        // Update positions based on new velocities
        for (int i = 0; i < NUM_BODIES; i++) {
            update_position(&bodies[i]);
            printf("%s: x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n",
                   bodies[i].name,
                   bodies[i].x,
                   bodies[i].y,
                   bodies[i].vx,
                   bodies[i].vy);
        }
        printf("\n");
        
        // Wait for half a second before the next update
        usleep(500000); // 500000 microseconds = 0.5 seconds
    }
}

int main() {
    Body bodies[NUM_BODIES] = {
        {"Sun", 1.989e30, 0.0, 0.0, 0.0, 0.0},
        {"Earth", 5.972e24, 1.496e11, 0.0, 0.0, 29780.0},
        {"Mars", 6.417e23, 2.279e11, 0.0, 0.0, 24077.0},
        {"Jupiter", 1.898e27, 7.786e11, 0.0, 0.0, 13070.0},
        {"Venus", 4.867e24, 1.082e11, 0.0, 0.0, 35060.0}
    };

    printf("Gravity Simulation Start:\n");
    simulate(bodies);

    return 0;
}