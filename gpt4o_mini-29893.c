//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1 // Time step in seconds
#define NUM_BODIES 3 // Number of celestial bodies
#define MAX_ITERATIONS 1000

typedef struct {
    double mass;
    double x, y;
    double vx, vy;
} Body;

void initialize_bodies(Body bodies[]) {
    // Initialize body properties: mass, positions, and velocities
    bodies[0].mass = 5.972e24; // Earth's mass in kg
    bodies[0].x = 0;
    bodies[0].y = 0;
    bodies[0].vx = 0;
    bodies[0].vy = 0;

    bodies[1].mass = 7.348e22; // Moon's mass in kg
    bodies[1].x = 384400000; // position in meters
    bodies[1].y = 0;
    bodies[1].vx = 0; // Initial velocity 0 in x
    bodies[1].vy = 1022; // Initial velocity in y

    bodies[2].mass = 6.4171e23; // Mars' mass in kg
    bodies[2].x = 227940000; // position in meters
    bodies[2].y = 0;
    bodies[2].vx = 0; // Initial velocity 0 in x
    bodies[2].vy = 24077; // Initial velocity in y
}

void update_velocity(Body *b1, Body *b2) {
    double dx = b2->x - b1->x;
    double dy = b2->y - b1->y;
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return; // Avoid singularity

    double force = (G * b1->mass * b2->mass) / (distance * distance);
    double ax = force / b1->mass * (dx / distance);
    double ay = force / b1->mass * (dy / distance);

    b1->vx += ax * TIME_STEP;
    b1->vy += ay * TIME_STEP;
}

void update_position(Body *body) {
    body->x += body->vx * TIME_STEP;
    body->y += body->vy * TIME_STEP;
}

void simulate(Body bodies[]) {
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        // Clear velocities for each body
        for (int i = 0; i < NUM_BODIES; i++) {
            double net_fx = 0;
            double net_fy = 0;

            // Calculate net forces from all other bodies
            for (int j = 0; j < NUM_BODIES; j++) {
                if (i != j) {
                    double dx = bodies[j].x - bodies[i].x;
                    double dy = bodies[j].y - bodies[i].y;
                    double distance = sqrt(dx * dx + dy * dy);
                    if (distance == 0) continue; // Avoid singularity

                    double force = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                    net_fx += force * (dx / distance);
                    net_fy += force * (dy / distance);
                }
            }

            // Update velocity based on net forces
            bodies[i].vx += (net_fx / bodies[i].mass) * TIME_STEP;
            bodies[i].vy += (net_fy / bodies[i].mass) * TIME_STEP;
        }

        // Update positions for each body
        for (int i = 0; i < NUM_BODIES; i++) {
            update_position(&bodies[i]);
        }

        // Log positions to the console
        printf("Iteration %d:\n", iteration);
        for (int i = 0; i < NUM_BODIES; i++) {
            printf("Body %d - Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n",
                   i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
        }
        printf("\n");
    }
}

int main() {
    Body bodies[NUM_BODIES];
    initialize_bodies(bodies);
    simulate(bodies);
    return 0;
}