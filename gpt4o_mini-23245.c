//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11  // Gravitational constant
#define PI 3.14159265358979323846
#define NUM_BODIES 5   // Number of celestial bodies
#define TIME_STEP 1.0  // Time step for simulation
#define TOTAL_TIME 100 // Total time for simulation

typedef struct {
    char name[20];
    double mass;     // Mass in kg
    double pos[2];   // Position in meters (x, y)
    double vel[2];   // Velocity in meters/second (vx, vy)
    double acc[2];   // Acceleration in meters/second^2 (ax, ay)
} Body;

void init_bodies(Body bodies[]) {
    strcpy(bodies[0].name, "Earth");
    bodies[0].mass = 5.972e24;
    bodies[0].pos[0] = 0.0; bodies[0].pos[1] = 0.0;
    bodies[0].vel[0] = 0.0; bodies[0].vel[1] = 0.0;

    strcpy(bodies[1].name, "Mars");
    bodies[1].mass = 0.64171e24;
    bodies[1].pos[0] = 227.9e9; bodies[1].pos[1] = 0.0;
    bodies[1].vel[0] = 0.0; bodies[1].vel[1] = 24.077e3;

    strcpy(bodies[2].name, "Venus");
    bodies[2].mass = 4.8675e24;
    bodies[2].pos[0] = 108.2e9; bodies[2].pos[1] = 0.0;
    bodies[2].vel[0] = 0.0; bodies[2].vel[1] = 35.02e3;

    strcpy(bodies[3].name, "Jupiter");
    bodies[3].mass = 1.898e27;
    bodies[3].pos[0] = 778.5e9; bodies[3].pos[1] = 0.0;
    bodies[3].vel[0] = 0.0; bodies[3].vel[1] = 13.07e3;

    strcpy(bodies[4].name, "Saturn");
    bodies[4].mass = 5.683e26;
    bodies[4].pos[0] = 1427e9; bodies[4].pos[1] = 0.0;
    bodies[4].vel[0] = 0.0; bodies[4].vel[1] = 9.69e3;
}

void calculate_gravity(Body* a, Body* b) {
    double dx = b->pos[0] - a->pos[0];
    double dy = b->pos[1] - a->pos[1];
    double distance = sqrt(dx * dx + dy * dy);

    if (distance > 0) {
        double force = (G * a->mass * b->mass) / (distance * distance);
        double fx = force * (dx / distance);
        double fy = force * (dy / distance);
        a->acc[0] += fx / a->mass;
        a->acc[1] += fy / a->mass;
        b->acc[0] -= fx / b->mass; // Action = negative reaction
        b->acc[1] -= fy / b->mass; 
    }
}

void update_positions_and_velocities(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vel[0] += bodies[i].acc[0] * TIME_STEP;
        bodies[i].vel[1] += bodies[i].acc[1] * TIME_STEP;
        bodies[i].pos[0] += bodies[i].vel[0] * TIME_STEP;
        bodies[i].pos[1] += bodies[i].vel[1] * TIME_STEP;

        // Reset acceleration after each step
        bodies[i].acc[0] = 0.0;
        bodies[i].acc[1] = 0.0;
    }
}

void print_status(int step, Body bodies[]) {
    printf("Time: %d s\n", step);
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%s: Position(%.2f, %.2f) Velocity(%.2f, %.2f)\n",
               bodies[i].name, bodies[i].pos[0], bodies[i].pos[1],
               bodies[i].vel[0], bodies[i].vel[1]);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES];
    init_bodies(bodies);

    for (int step = 0; step < TOTAL_TIME; step++) {
        for (int i = 0; i < NUM_BODIES; i++) {
            for (int j = 0; j < NUM_BODIES; j++) {
                if (i != j) {
                    calculate_gravity(&bodies[i], &bodies[j]);
                }
            }
        }
        update_positions_and_velocities(bodies);
        print_status(step, bodies);
    }

    return 0;
}