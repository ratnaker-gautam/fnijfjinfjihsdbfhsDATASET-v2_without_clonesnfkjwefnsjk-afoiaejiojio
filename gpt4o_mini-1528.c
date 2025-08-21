//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for the simulation
#define NUM_STEPS 1000 // Number of simulation steps
#define PLANET_NAME_LENGTH 20

typedef struct {
    char name[PLANET_NAME_LENGTH];
    double mass; // Mass in kilograms
    double position[2]; // Position (x, y) in meters
    double velocity[2]; // Velocity (vx, vy) in m/s
} Planet;

void initialize_planet(Planet *planet, const char *name, double mass, double x, double y, double vx, double vy) {
    snprintf(planet->name, PLANET_NAME_LENGTH, "%s", name);
    planet->mass = mass;
    planet->position[0] = x;
    planet->position[1] = y;
    planet->velocity[0] = vx;
    planet->velocity[1] = vy;
}

void calculate_gravitational_force(Planet *p1, Planet *p2, double *force) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return; // Avoid division by zero

    double F = (G * p1->mass * p2->mass) / (distance * distance);
    force[0] = F * (dx / distance); // Force in x direction
    force[1] = F * (dy / distance); // Force in y direction
}

void update_position(Planet *planet) {
    planet->position[0] += planet->velocity[0] * TIME_STEP;
    planet->position[1] += planet->velocity[1] * TIME_STEP;
}

void update_velocity(Planet *planet, double *force) {
    double ax = force[0] / planet->mass; // Acceleration in x
    double ay = force[1] / planet->mass; // Acceleration in y

    planet->velocity[0] += ax * TIME_STEP; // Update velocity in x
    planet->velocity[1] += ay * TIME_STEP; // Update velocity in y
}

void print_state(Planet *planet) {
    printf("%s: Position=(%.2f, %.2f), Velocity=(%.2f, %.2f)\n", 
           planet->name, 
           planet->position[0], 
           planet->position[1], 
           planet->velocity[0], 
           planet->velocity[1]);
}

int main() {
    Planet earth, moon;
    initialize_planet(&earth, "Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0);
    initialize_planet(&moon, "Moon", 7.342e22, 384400000.0, 0.0, 0.0, 1022.0); // Initial position and velocity

    double force[2]; // Store gravitational force components

    for (int step = 0; step < NUM_STEPS; step++) {
        // Calculate gravitational force between Earth and Moon
        calculate_gravitational_force(&earth, &moon, force);

        // Update velocities based on the gravitational force
        update_velocity(&earth, force); // Force on Earth is opposite to Moon
        update_velocity(&moon, (double[]){-force[0], -force[1]}); // Force on Moon

        // Update positions based on their velocities
        update_position(&earth);
        update_position(&moon);

        // Print the current state of the planets
        printf("Step %d:\n", step + 1);
        print_state(&earth);
        print_state(&moon);
        printf("\n");
        
        usleep(50000); // Sleep to slow down output for visibility
    }

    return 0;
}