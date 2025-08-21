//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265358979323846
#define MAX_CELLS 100

typedef struct {
    double mass;      // Mass of the celestial body
    double position[3]; // Position (x, y, z)
    double velocity[3]; // Velocity (vx, vy, vz)
    double force[3];    // Force vector
} Body;

void initialize_body(Body *body, double mass, double x, double y, double z) {
    body->mass = mass;
    body->position[0] = x;
    body->position[1] = y;
    body->position[2] = z;
    body->velocity[0] = 0.0;
    body->velocity[1] = 0.0;
    body->velocity[2] = 0.0;
    body->force[0] = 0.0;
    body->force[1] = 0.0;
    body->force[2] = 0.0;
}

void compute_gravitational_forces(Body *bodies, int count) {
    for (int i = 0; i < count; i++) {
        bodies[i].force[0] = 0.0;
        bodies[i].force[1] = 0.0;
        bodies[i].force[2] = 0.0;
        
        for (int j = 0; j < count; j++) {
            if (i != j) {
                double dx = bodies[j].position[0] - bodies[i].position[0];
                double dy = bodies[j].position[1] - bodies[i].position[1];
                double dz = bodies[j].position[2] - bodies[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force_magnitude = (G * bodies[i].mass * bodies[j].mass) / (distance * distance + 1e-10); // Avoid division by zero

                bodies[i].force[0] += force_magnitude * (dx / distance);
                bodies[i].force[1] += force_magnitude * (dy / distance);
                bodies[i].force[2] += force_magnitude * (dz / distance);
            }
        }
    }
}

void update_bodies(Body *bodies, int count, double dt) {
    for (int i = 0; i < count; i++) {
        bodies[i].velocity[0] += (bodies[i].force[0] / bodies[i].mass) * dt;
        bodies[i].velocity[1] += (bodies[i].force[1] / bodies[i].mass) * dt;
        bodies[i].velocity[2] += (bodies[i].force[2] / bodies[i].mass) * dt;

        bodies[i].position[0] += bodies[i].velocity[0] * dt;
        bodies[i].position[1] += bodies[i].velocity[1] * dt;
        bodies[i].position[2] += bodies[i].velocity[2] * dt;
    }
}

void print_bodies(Body *bodies, int count) {
    for (int i = 0; i < count; i++) {
        printf("Body %d: Position (%.2f, %.2f, %.2f) Velocity (%.2f, %.2f, %.2f)\n", i, 
                bodies[i].position[0], bodies[i].position[1], bodies[i].position[2],
                bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    int num_bodies = 5;
    Body bodies[MAX_CELLS];

    // Initialize the bodies with random mass and position
    for (int i = 0; i < num_bodies; i++) {
        double mass = ((rand() % 10) + 1) * 1e24; // Mass between 1e24 to 1e25 kg
        double x = (rand() % 2000) - 1000; // x position in range -1000 to 1000
        double y = (rand() % 2000) - 1000; // y position in range -1000 to 1000
        double z = (rand() % 2000) - 1000; // z position in range -1000 to 1000
        initialize_body(&bodies[i], mass, x, y, z);
    }

    double time_step = 0.01; // Time step in seconds
    int iterations = 1000; // Number of simulation iterations

    for (int t = 0; t < iterations; t++) {
        compute_gravitational_forces(bodies, num_bodies);
        update_bodies(bodies, num_bodies, time_step);
        
        if (t % 100 == 0) { // Print every 100 iterations
            printf("Time: %.2f seconds\n", t * time_step);
            print_bodies(bodies, num_bodies);
            printf("\n");
        }
    }

    return 0;
}