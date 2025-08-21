//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time increment for each iteration
#define NUM_PLANETS 3 // Total number of planets in the simulation

typedef struct {
    char name[20];
    double mass; // in kg
    double position[2]; // x and y positions
    double velocity[2]; // velocity in the x and y directions
} Planet;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Earth");
    planets[0].mass = 5.972e24;
    planets[0].position[0] = 0.0; // x position
    planets[0].position[1] = 0.0; // y position
    planets[0].velocity[0] = 0.0; // x velocity
    planets[0].velocity[1] = 0.0; // y velocity

    strcpy(planets[1].name, "Mars");
    planets[1].mass = 6.4171e23;
    planets[1].position[0] = 227.9e9; // x position in meters
    planets[1].position[1] = 0.0; // y position
    planets[1].velocity[0] = 0.0; // x velocity
    planets[1].velocity[1] = 24100; // y velocity in m/s

    strcpy(planets[2].name, "Venus");
    planets[2].mass = 4.8675e24;
    planets[2].position[0] = 108.2e9; // x position in meters
    planets[2].position[1] = 0.0; // y position
    planets[2].velocity[0] = 0.0; // x velocity
    planets[2].velocity[1] = 35000; // y velocity in m/s
}

void updateVelocity(Planet *planet, Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (planet != &planets[i]) {
            double dx = planets[i].position[0] - planet->position[0];
            double dy = planets[i].position[1] - planet->position[1];
            double distance = sqrt(dx * dx + dy * dy);
            if (distance > 0) {
                double force = G * (planet->mass * planets[i].mass) / (distance * distance);
                // Update velocity based on force
                planet->velocity[0] += (force / planet->mass) * (dx / distance) * TIME_STEP;
                planet->velocity[1] += (force / planet->mass) * (dy / distance) * TIME_STEP;
            }
        }
    }
}

void updatePosition(Planet *planet) {
    planet->position[0] += planet->velocity[0] * TIME_STEP;
    planet->position[1] += planet->velocity[1] * TIME_STEP;
}

void printStatus(Planet planets[]) {
    printf("Current positions and velocities of the planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("Position: (%.2e, %.2e)\n", planets[i].position[0], planets[i].position[1]);
        printf("Velocity: (%.2e, %.2e)\n", planets[i].velocity[0], planets[i].velocity[1]);
        printf("-------------------------------------\n");
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    printf("Welcome to the Planet Gravity Simulation!\n");
    printf("We will simulate the gravitational interactions among three planets.\n");

    for (int steps = 0; steps < 1000; steps++) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            updateVelocity(&planets[i], planets);
        }
        for (int i = 0; i < NUM_PLANETS; i++) {
            updatePosition(&planets[i]);
        }
        printStatus(planets);
        usleep(100000); // Sleep for 0.1 seconds for better visualization
    }

    printf("Simulation finished! Thank you for experiencing the wonders of gravity.\n");
    return 0;
}