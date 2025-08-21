//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_CELESTIAL_BODIES 8
#define SIMULATION_STEPS 100
#define PI 3.14159265358979323846
#define ORBITAL_RADIUS(scale, i) (scale * (i + 1))  // Simplistic model

typedef struct {
    char name[20];
    double orbital_radius; // Radius from the sun
    double orbital_speed;  // Speed of orbit in radians
    double current_angle;   // Current angle in radians
} CelestialBody;

void initializeCelestialBodies(CelestialBody bodies[]) {
    // Initialize the celestial bodies with names, orbital radius and speeds
    const char *names[NUM_CELESTIAL_BODIES] = {
        "Mercury", "Venus", "Earth", "Mars", 
        "Jupiter", "Saturn", "Uranus", "Neptune"
    };
    
    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        strncpy(bodies[i].name, names[i], 20);
        bodies[i].orbital_radius = ORBITAL_RADIUS(10, i);
        bodies[i].orbital_speed = (2 * PI) / (NUM_CELESTIAL_BODIES - i); // Simplified speed
        bodies[i].current_angle = 0.0;
    }
}

void updatePositions(CelestialBody bodies[]) {
    // Update the current angle of each celestial body
    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        bodies[i].current_angle += bodies[i].orbital_speed;
        if (bodies[i].current_angle >= 2 * PI) {
            bodies[i].current_angle -= 2 * PI; // Loop back
        }
    }
}

void printPositions(CelestialBody bodies[]) {
    // Print the current positions of the celestial bodies
    for (int i = 0; i < NUM_CELESTIAL_BODIES; i++) {
        double x = bodies[i].orbital_radius * cos(bodies[i].current_angle);
        double y = bodies[i].orbital_radius * sin(bodies[i].current_angle);
        printf("%s: Position (x: %.2f, y: %.2f)\n", bodies[i].name, x, y);
    }
}

int main() {
    CelestialBody solarSystem[NUM_CELESTIAL_BODIES];
    initializeCelestialBodies(solarSystem);

    printf("Starting Solar System Simulation...\n");

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printf("\nStep %d:\n", step);
        printPositions(solarSystem);
        updatePositions(solarSystem);
        sleep(1); // Simulate a time delay for each step
    }

    printf("Simulation completed.\n");
    
    return 0;
}