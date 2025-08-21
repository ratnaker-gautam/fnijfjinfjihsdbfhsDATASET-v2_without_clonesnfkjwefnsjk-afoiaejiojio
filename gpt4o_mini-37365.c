//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: satisfied
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1 // Time step in seconds
#define NUM_PLANETS 5

// Structure to hold a planet's information
typedef struct {
    char name[20];
    double mass; // in kg
    double position[3]; // x, y, z positions
    double velocity[3]; // x, y, z velocity
} Planet;

// Function to calculate the gravitational force between two planets
void calculate_gravitational_force(Planet *p1, Planet *p2, double *force) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double dz = p2->position[2] - p1->position[2];
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    
    if (distance == 0) {
        force[0] = force[1] = force[2] = 0;
        return;
    }
    
    double magnitude = (G * p1->mass * p2->mass) / (distance * distance);
    force[0] = (magnitude * dx) / distance;
    force[1] = (magnitude * dy) / distance;
    force[2] = (magnitude * dz) / distance;
}

// Function to update the position and velocity of a planet based on the forces acting on it
void update_planet(Planet *planet, double forces[NUM_PLANETS][3], double total_time) {
    // Update velocities with the accumulated forces
    for (int i = 0; i < NUM_PLANETS; i++) {
        planet->velocity[0] += forces[i][0] / planet->mass * TIME_STEP;
        planet->velocity[1] += forces[i][1] / planet->mass * TIME_STEP;
        planet->velocity[2] += forces[i][2] / planet->mass * TIME_STEP;
    }
    
    // Update positions based on the new velocities
    planet->position[0] += planet->velocity[0] * TIME_STEP;
    planet->position[1] += planet->velocity[1] * TIME_STEP;
    planet->position[2] += planet->velocity[2] * TIME_STEP;
}

// Function to print planet details
void print_planets(Planet planets[]) {
    printf("\nPlanet Positions and Velocities:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Position(%.2f, %.2f, %.2f) Velocity(%.2f, %.2f, %.2f)\n",
               planets[i].name, planets[i].position[0], planets[i].position[1], planets[i].position[2],
               planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, {0, 0, 0}, {0, 0, 0}},
        {"Mars", 6.417e23, {227.9e9, 0, 0}, {0, 24077, 0}},
        {"Venus", 4.867e24, {108.2e9, 0, 0}, {0, 35020, 0}},
        {"Jupiter", 1.898e27, {778.5e9, 0, 0}, {0, 13070, 0}},
        {"Saturn", 5.683e26, {1433.5e9, 0, 0}, {0, 9700, 0}},
    };

    double forces[NUM_PLANETS][3];

    // Simulation loop
    for (int time = 0; time < 10000; time += TIME_STEP) {
        // Reset forces for each planet
        for (int i = 0; i < NUM_PLANETS; i++) {
            forces[i][0] = forces[i][1] = forces[i][2] = 0;
        }
        
        // Calculate forces between all planet pairs
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    double force[3];
                    calculate_gravitational_force(&planets[i], &planets[j], force);
                    forces[i][0] += force[0];
                    forces[i][1] += force[1];
                    forces[i][2] += force[2];
                }
            }
        }

        // Update each planet
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_planet(&planets[i], forces, time);
        }

        // Print the current state of planets
        print_planets(planets);
    }

    return 0;
}