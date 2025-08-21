//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: real-life
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100

typedef struct {
    char name[20];
    double distance; // in astronomical units
    double speed; // in degrees per day
    double angle; // current angle in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize the planets with their distance from the sun and speed
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 0.39;
    planets[0].speed = 147.1; // degrees per day

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 0.72;
    planets[1].speed =  112.3;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 1.00;
    planets[2].speed =  360.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 1.52;
    planets[3].speed =  68.8;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 5.20;
    planets[4].speed =  12.4;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 9.58;
    planets[5].speed =  9.6;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 19.22;
    planets[6].speed =  6.8;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 30.05;
    planets[7].speed =  5.4;
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed; // Update angle based on speed
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Keep within 0-360 degrees
        }
    }
}

void printPositions(Planet planets[], int step) {
    printf("Step %d:\n", step);
    printf("-------------------------------------------------\n");
    printf("Planet\t\tDistance (AU)\tAngle (degrees)\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%-10s\t%.2f\t\t%.2f\n", planets[i].name, planets[i].distance, planets[i].angle);
    }
    printf("-------------------------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printPositions(planets, step);
        updatePlanetPositions(planets);
        usleep(300000); // Sleep for 300 milliseconds to create a pause for visibility
    }

    return 0;
}