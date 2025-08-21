//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: relaxed
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define PI 3.14159265358979323846
#define NUM_PLANETS 5
#define TIME_STEP 60 // seconds
#define SIMULATION_TIME 3600 // total simulation time in seconds

typedef struct {
    double mass; // in kg
    double position[2]; // x, y coordinates
    double velocity[2]; // velocity in x, y
} Planet;

void initializePlanets(Planet planets[]) {
    srand(time(NULL)); // seed for randomness

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = (rand() % 500 + 100) * 1e24; // mass between 100 and 600 times 10^24 kg
        planets[i].position[0] = (rand() % 2000 - 1000) * 1e3; // x position between -1000 to 1000 km
        planets[i].position[1] = (rand() % 2000 - 1000) * 1e3; // y position between -1000 to 1000 km
        planets[i].velocity[0] = (rand() % 200 - 100) * 1e3; // velocity in x (km/s)
        planets[i].velocity[1] = (rand() % 200 - 100) * 1e3; // velocity in y (km/s)
    }
}

double calculateDistance(Planet a, Planet b) {
    return sqrt(pow(b.position[0] - a.position[0], 2) + 
                 pow(b.position[1] - a.position[1], 2));
}

void updateVelocities(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double distance = calculateDistance(planets[i], planets[j]);
                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                
                // Calculate the acceleration caused by the gravitational force
                double ax = force * (planets[j].position[0] - planets[i].position[0]) / (distance * planets[i].mass);
                double ay = force * (planets[j].position[1] - planets[i].position[1]) / (distance * planets[i].mass);
                
                // Update the velocities
                planets[i].velocity[0] += ax * TIME_STEP;
                planets[i].velocity[1] += ay * TIME_STEP;
            }
        }
    }
}

void updatePositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
    }
}

void printPlanetStatus(int timeStep, Planet planets[]) {
    printf("Time: %d seconds\n", timeStep);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d:\n", i + 1);
        printf(" Mass: %.2e kg\n", planets[i].mass);
        printf(" Position: (%.2f, %.2f) km\n", planets[i].position[0] / 1e3, planets[i].position[1] / 1e3);
        printf(" Velocity: (%.2f, %.2f) km/s\n\n", planets[i].velocity[0] / 1e3, planets[i].velocity[1] / 1e3);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    for (int timeStep = 0; timeStep <= SIMULATION_TIME; timeStep += TIME_STEP) {
        printPlanetStatus(timeStep, planets);
        updateVelocities(planets);
        updatePositions(planets);
    }

    return 0;
}