//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time increment for simulation step
#define NUM_PLANETS 5 // Number of planets in the simulation
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double mass;
    double pos[3];  // x, y, z coordinates
    double vel[3];  // x, y, z velocity
} Planet;

void initialize_planets(Planet planets[]) {
    const char* names[NUM_PLANETS] = {"Earth", "Mars", "Venus", "Jupiter", "Saturn"};
    
    for(int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, MAX_NAME_LENGTH, "%s", names[i]);
        planets[i].mass = 5.972e24 * (i + 1); // mass increases with each planet
        planets[i].pos[0] = ((double)rand() / RAND_MAX) * 1e11 - 5e10; // Random x position
        planets[i].pos[1] = ((double)rand() / RAND_MAX) * 1e11 - 5e10; // Random y position
        planets[i].pos[2] = ((double)rand() / RAND_MAX) * 1e11 - 5e10; // Random z position
        
        planets[i].vel[0] = ((double)rand() / RAND_MAX) * 1e4; // Random x velocity
        planets[i].vel[1] = ((double)rand() / RAND_MAX) * 1e4; // Random y velocity
        planets[i].vel[2] = ((double)rand() / RAND_MAX) * 1e4; // Random z velocity
    }
}

void compute_gravitational_forces(Planet planets[], double forces[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < 3; j++) {
            forces[i][j] = 0.0; // Initialize forces to zero
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].pos[0] - planets[i].pos[0];
                double dy = planets[j].pos[1] - planets[i].pos[1];
                double dz = planets[j].pos[2] - planets[i].pos[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * (planets[i].mass * planets[j].mass) / (distance * distance);
                
                forces[i][0] += force * (dx / distance);
                forces[i][1] += force * (dy / distance);
                forces[i][2] += force * (dz / distance);
            }
        }
    }
}

void update_positions(Planet planets[], double forces[][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < 3; j++) {
            planets[i].vel[j] += forces[i][j] / planets[i].mass * TIME_STEP;
            planets[i].pos[j] += planets[i].vel[j] * TIME_STEP;
        }
    }
}

void print_planets(Planet planets[]) {
    printf("Planet State:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Position(%f, %f, %f), Velocity(%f, %f, %f)\n",
               planets[i].name, planets[i].pos[0], planets[i].pos[1], planets[i].pos[2],
               planets[i].vel[0], planets[i].vel[1], planets[i].vel[2]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Planet planets[NUM_PLANETS];
    double forces[NUM_PLANETS][3];

    initialize_planets(planets);
    
    for (int step = 0; step < 1000; step++) { // Run 1000 steps of simulation
        compute_gravitational_forces(planets, forces);
        update_positions(planets, forces);
        if (step % 100 == 0) { // Print state every 100 steps
            print_planets(planets);
            printf("Step: %d\n", step);
        }
    }

    return 0;
}