//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// define the number of planets
#define NUM_PLANETS 8

// define the planet structure
typedef struct {
    char name[20];
    double distance;
    double velocity;
    double mass;
} Planet;

// define the solar system
Planet solarSystem[NUM_PLANETS] = {
    {"Mercury", 0.39, 48.33, 0.055},
    {"Venus", 0.72, 35.02, 0.815},
    {"Earth", 1.00, 29.78, 1.00},
    {"Mars", 1.52, 24.13, 0.107},
    {"Jupiter", 5.20, 13.07, 317.83},
    {"Saturn", 9.58, 9.64, 95.16},
    {"Uranus", 19.18, 6.77, 14.54},
    {"Neptune", 30.07, 5.43, 17.15}
};

// define the time step for the simulation
#define TIME_STEP 86400 // one day

// define the gravitational constant
#define G 6.674E-11

// define the simulation function
void simulate(double dt) {
    // loop over all planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        // calculate the force on this planet due to all other planets
        double forceX = 0;
        double forceY = 0;
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i!= j) {
                double dx = solarSystem[j].distance - solarSystem[i].distance;
                double dy = solarSystem[j].velocity - solarSystem[i].velocity;
                double r = sqrt(dx*dx + dy*dy);
                double f = G * solarSystem[i].mass * solarSystem[j].mass / (r*r);
                forceX += dx * f;
                forceY += dy * f;
            }
        }
        // update the velocity of this planet
        solarSystem[i].velocity += forceX * dt / solarSystem[i].distance;
        solarSystem[i].velocity += forceY * dt / solarSystem[i].distance;
        // update the position of this planet
        solarSystem[i].distance += solarSystem[i].velocity * dt;
    }
}

// define the print function
void printSolarSystem() {
    // loop over all planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: distance = %.2f AU, velocity = %.2f AU/day\n", solarSystem[i].name, solarSystem[i].distance, solarSystem[i].velocity);
    }
}

// define the main function
int main() {
    // seed the random number generator
    srand(time(NULL));

    // simulate for 365 days
    for (int i = 0; i < 365; i++) {
        // print the current state of the solar system
        printf("Day %d:\n", i+1);
        printSolarSystem();
        // simulate one day
        simulate(TIME_STEP);
    }

    return 0;
}