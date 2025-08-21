//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5 // Number of planets in the simulation
#define SIMULATION_TIME 100 // Duration of the simulation in seconds
#define TIME_STEP 0.01 // Time increment for each simulation step
#define PI 3.14159265

// Structure to represent a celestial body (planet)
typedef struct {
    char name[20];
    double mass; // in kg
    double position[2]; // x, y coordinates
    double velocity[2]; // x, y velocity
} Planet;

// Function to compute the gravitational force exerted on planet i by planet j
void compute_gravitational_force(Planet *a, Planet *b, double *fx, double *fy) {
    double dx = b->position[0] - a->position[0];
    double dy = b->position[1] - a->position[1];
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) return; // Avoid division by zero

    double force = (G * a->mass * b->mass) / (distance * distance);
    *fx += force * (dx / distance); // Force in x direction
    *fy += force * (dy / distance); // Force in y direction
}

// Function to update the position and velocity of each planet
void update_planets(Planet planets[], double time_step) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double fx_total = 0.0;
        double fy_total = 0.0;

        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                compute_gravitational_force(&planets[i], &planets[j], &fx_total, &fy_total);
            }
        }

        // Update velocity based on the computed forces
        planets[i].velocity[0] += (fx_total / planets[i].mass) * time_step;
        planets[i].velocity[1] += (fy_total / planets[i].mass) * time_step;

        // Update position based on velocity
        planets[i].position[0] += planets[i].velocity[0] * time_step;
        planets[i].position[1] += planets[i].velocity[1] * time_step;
    }
}

// Function to print the position of planets
void print_planets(Planet planets[]) {
    printf("Planet Positions:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%.2f, %.2f)\n", planets[i].name, planets[i].position[0], planets[i].position[1]);
    }
    printf("\n");
}

// Main Simulation Function
int main() {
    srand(time(NULL));

    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, {0, 0}, {0, 0}}, // Earth's mass and position
        {"Mars", 6.4171e23, {227.9e9, 0}, {0, 24.077}}, // Mars
        {"Venus", 4.8675e24, {1.082e11, 0}, {0, 35.02}}, // Venus
        {"Jupiter", 1.898e27, {778.5e9, 0}, {0, 13.07}}, // Jupiter
        {"Saturn", 5.683e26, {1433.53e9, 0}, {0, 9.69}} // Saturn
    };

    double time = 0.0;

    while (time < SIMULATION_TIME) {
        printf("Time: %.2f s\n", time);
        print_planets(planets);
        update_planets(planets, TIME_STEP);
        time += TIME_STEP;
    }

    return 0;
}