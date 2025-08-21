//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_TIME 5000 // in milliseconds
#define DISTANCE_FACTOR 4.0e8 // Distance to the sun in kilometers for scaling

typedef struct {
    const char* name;
    double distance; // Distance from the sun
    double orbitSpeed; // Speed of orbit in km/s
    double angle; // Current angle in orbit
} Planet;

Planet solarSystem[NUM_PLANETS] = {
    {"Mercury", 0.39 * DISTANCE_FACTOR, 47.87, 0.0},
    {"Venus", 0.72 * DISTANCE_FACTOR, 35.02, 0.0},
    {"Earth", 1.0 * DISTANCE_FACTOR, 29.78, 0.0},
    {"Mars", 1.52 * DISTANCE_FACTOR, 24.07, 0.0},
    {"Jupiter", 5.20 * DISTANCE_FACTOR, 13.07, 0.0},
    {"Saturn", 9.58 * DISTANCE_FACTOR, 9.69, 0.0},
    {"Uranus", 19.2 * DISTANCE_FACTOR, 6.81, 0.0},
    {"Neptune", 30.07 * DISTANCE_FACTOR, 5.43, 0.0}
};

void updateOrbit(Planet* planet) {
    planet->angle += (planet->orbitSpeed * (SIMULATION_TIME / 1000.0)) / planet->distance;
    if (planet->angle > 360.0) {
        planet->angle -= 360.0;
    }
}

void drawPlanet(Planet planet) {
    // Simulate a post-apocalyptic setting with ASCII art
    int posX = (int)(cos(planet.angle * M_PI / 180.0) * planet.distance / DISTANCE_FACTOR) + 40; // Center of console
    int posY = (int)(sin(planet.angle * M_PI / 180.0) * planet.distance / DISTANCE_FACTOR) + 12; // Center of console

    // Display the planet
    for (int i = 0; i < 24; i++) {
        if (posX == i) {
            printf("%s 🌑\n", planet.name);
        } else {
            printf("\n");
        }
    }
}

void simulateSolarSystem() {
    printf("\n--- Welcome to the Post-Apocalyptic Solar System Simulation ---\n");
    printf("Stars are fading, planets drift, remnants of the past pursue echoes of civilization...\n\n");

    for (int t = 0; t < 10; t++) { // Simulate for 10 cycles
        printf("Cycle %d:\n", t + 1);
        for (int i = 0; i < NUM_PLANETS; i++) {
            updateOrbit(&solarSystem[i]);
            drawPlanet(solarSystem[i]);
        }

        printf("Press Ctrl+C to stop simulation...\n");
        sleep(5); // Wait for 5 seconds
        printf("\n");
    }

    printf("The remnants of the universe continue drifting...\n");
}

int main() {
    simulateSolarSystem();
    return 0;
}