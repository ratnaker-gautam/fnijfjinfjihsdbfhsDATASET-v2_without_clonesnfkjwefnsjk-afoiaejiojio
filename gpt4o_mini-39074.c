//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define MAX_CELLS 100
#define MAX_BODIES 10
#define DT 1     // Time step for simulation, in seconds
#define SIM_TIME 100 // Total simulation time, in seconds

typedef struct {
    char name[20];
    double mass;      // in kg
    double position[3]; // x, y, z coordinates
    double velocity[3]; // vx, vy, vz velocity components
} Body;

void initialize_bodies(Body *bodies, int *body_count) {
    srand(time(NULL));
    
    // Generating random celestial bodies with random mass, position, and velocity
    for (int i = 0; i < MAX_BODIES; i++) {
        snprintf(bodies[i].name, 20, "Body%d", i);
        bodies[i].mass = (rand() % 1000 + 1) * 1e24; // Mass from 1e24 kg to 1e27 kg
        for (int j = 0; j < 3; j++) {
            bodies[i].position[j] = (rand() % 20000) - 10000; // Random position within a certain range
            bodies[i].velocity[j] = ((rand() % 200) - 100) * 1000; // Random velocity in m/s
        }
    }
    *body_count = MAX_BODIES;
}

void calculate_gravity(Body *bodies, int body_count) {
    double force[3];
    for (int i = 0; i < body_count; i++) {
        for (int j = 0; j < 3; j++) {
            force[j] = 0; // Resetting force to zero for each body
        }

        for (int j = 0; j < body_count; j++) {
            if (i != j) { // Skip self-interaction
                double distance_vector[3];
                double distance = 0;

                // Calculate distance vector and overall distance
                for (int k = 0; k < 3; k++) {
                    distance_vector[k] = bodies[j].position[k] - bodies[i].position[k];
                    distance += distance_vector[k] * distance_vector[k];
                }
                distance = sqrt(distance);

                // Calculate gravitational force
                if (distance > 0) {
                    double f = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                    for (int k = 0; k < 3; k++) {
                        force[k] += f * (distance_vector[k] / distance); // Normalizing the force vector
                    }
                }
            }
        }

        // Update velocities based on computed forces
        for (int j = 0; j < 3; j++) {
            bodies[i].velocity[j] += (force[j] / bodies[i].mass) * DT; // a = F/m
        }
    }
}

void update_positions(Body *bodies, int body_count) {
    for (int i = 0; i < body_count; i++) {
        for (int j = 0; j < 3; j++) {
            bodies[i].position[j] += bodies[i].velocity[j] * DT; // Simple Euler integration
        }
    }
}

void print_bodies(const Body *bodies, int body_count, int simulation_step) {
    printf("Step %d:\n", simulation_step);
    for (int i = 0; i < body_count; i++) {
        printf("%s -> Position: (%.2f, %.2f, %.2f), Velocity: (%.2f, %.2f, %.2f)\n",
               bodies[i].name,
               bodies[i].position[0], bodies[i].position[1], bodies[i].position[2],
               bodies[i].velocity[0], bodies[i].velocity[1], bodies[i].velocity[2]);
    }
    printf("\n");
}

int main() {
    Body bodies[MAX_BODIES];
    int body_count;

    initialize_bodies(bodies, &body_count);

    printf("Starting Gravity Simulation...\n");
    for (int step = 0; step < SIM_TIME; step++) {
        calculate_gravity(bodies, body_count);
        update_positions(bodies, body_count);
        print_bodies(bodies, body_count, step);
    }
    printf("Simulation Completed.\n");

    return 0;
}