//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // seconds
#define NUM_BODIES 3 // Number of celestial bodies

typedef struct {
    char name[20];
    double mass; // in kg
    double position[2]; // x, y position in meters
    double velocity[2]; // x, y velocity in m/s
} Body;

void initialize_bodies(Body bodies[]) {
    // Sun
    bodies[0].mass = 1.989e30;
    bodies[0].position[0] = 0.0; 
    bodies[0].position[1] = 0.0;
    bodies[0].velocity[0] = 0.0;
    bodies[0].velocity[1] = 0.0;
    snprintf(bodies[0].name, sizeof(bodies[0].name), "Sun");

    // Earth
    bodies[1].mass = 5.972e24;
    bodies[1].position[0] = 1.496e11; // 1 AU
    bodies[1].position[1] = 0.0;
    bodies[1].velocity[0] = 0.0;
    bodies[1].velocity[1] = 29780.0; // Earth's velocity in m/s
    snprintf(bodies[1].name, sizeof(bodies[1].name), "Earth");

    // Moon
    bodies[2].mass = 7.347673e22;
    bodies[2].position[0] = 1.496e11 + 3.844e8; // Moon's distance from Earth
    bodies[2].position[1] = 0.0;
    bodies[2].velocity[0] = 0.0;
    bodies[2].velocity[1] = 29780.0 + 1022.0; // Moon's velocity
    snprintf(bodies[2].name, sizeof(bodies[2].name), "Moon");
}

void update_positions(Body *bodies) {
    double forces[NUM_BODIES][2] = {0};

    // Calculate gravitational forces
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].position[0] - bodies[i].position[0];
                double dy = bodies[j].position[1] - bodies[i].position[1];
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                forces[i][0] += force * (dx / distance); // fx
                forces[i][1] += force * (dy / distance); // fy
            }
        }
    }

    // Update velocities and positions
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].velocity[0] += (forces[i][0] / bodies[i].mass) * TIME_STEP;
        bodies[i].velocity[1] += (forces[i][1] / bodies[i].mass) * TIME_STEP;
        
        bodies[i].position[0] += bodies[i].velocity[0] * TIME_STEP;
        bodies[i].position[1] += bodies[i].velocity[1] * TIME_STEP;
    }
}

void print_state(Body *bodies, int step) {
    printf("Step %d:\n", step);
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%s: Position (%.2e, %.2e) m, Velocity (%.2e, %.2e) m/s\n", 
            bodies[i].name, bodies[i].position[0], bodies[i].position[1], 
            bodies[i].velocity[0], bodies[i].velocity[1]);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES];
    initialize_bodies(bodies);

    for (int step = 0; step < 100; step++) {
        print_state(bodies, step);
        update_positions(bodies);
        usleep(50000); // Sleep for a short period to simulate time passing
    }

    return 0;
}