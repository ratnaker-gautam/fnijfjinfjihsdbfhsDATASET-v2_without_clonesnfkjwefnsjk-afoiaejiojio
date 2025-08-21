//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11  // Gravitational constant
#define TIME_STEP 0.01 // Time step for simulation
#define NUM_BODIES 3   // Number of bodies

typedef struct {
    double mass;
    double pos[2];  // Position (x, y)
    double vel[2];  // Velocity (vx, vy)
} Body;

void compute_gravitational_forces(Body bodies[], double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        forces[i][0] = 0; // Reset X force
        forces[i][1] = 0; // Reset Y force
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].pos[0] - bodies[i].pos[0];
                double dy = bodies[j].pos[1] - bodies[i].pos[1];
                double distance = sqrt(dx * dx + dy * dy);
                double force_magnitude = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                forces[i][0] += force_magnitude * (dx / distance);
                forces[i][1] += force_magnitude * (dy / distance);
            }
        }
    }
}

void update_bodies(Body bodies[], double forces[][2]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vel[0] += forces[i][0] / bodies[i].mass * TIME_STEP;
        bodies[i].vel[1] += forces[i][1] / bodies[i].mass * TIME_STEP;
        bodies[i].pos[0] += bodies[i].vel[0] * TIME_STEP;
        bodies[i].pos[1] += bodies[i].vel[1] * TIME_STEP;
    }
}

void print_positions(Body bodies[]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: Position (%.2f, %.2f)\n", i, bodies[i].pos[0], bodies[i].pos[1]);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES] = {
        {5.972e24, {0.0, 0.0}, {0.0, 0.0}},    // Earth
        {7.348e22, {384400000.0, 0.0}, {0.0, 1022.0}}, // Moon
        {1.989e30, {1.496e11, 0.0}, {0.0, 29780.0}} // Sun
    };
    
    double forces[NUM_BODIES][2];
    
    printf("Initial positions of celestial bodies:\n");
    print_positions(bodies);
    
    for (int i = 0; i < 1000; i++) { // Simulate for 1000 time steps
        compute_gravitational_forces(bodies, forces);
        update_bodies(bodies, forces);
        print_positions(bodies);
        usleep(100000); // Sleep for 0.1 seconds
    }

    return 0;
}