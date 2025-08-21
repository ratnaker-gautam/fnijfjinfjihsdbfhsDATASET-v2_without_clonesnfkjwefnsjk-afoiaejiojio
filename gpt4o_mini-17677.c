//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define SUN_MASS 1.989e30  // kg, mass of the sun
#define G 6.67430e-11      // m^3 kg^−1 s^−2, gravitational constant
#define TIME_STEP 86400    // One day in seconds
#define SCALE 5e10         // scale for output representation

typedef struct {
    char name[20];
    double mass;          // mass in kg
    double distance;      // distance from sun in meters
    double radius;        // radius in meters
    double xVel;         // X velocity in m/s
    double yVel;         // Y velocity in m/s
    double xPos;         // X position in m
    double yPos;         // Y position in m
} Planet;

void initializePlanets(Planet *planets) {
    // Initialize planets with name, mass, distance from sun, radius, initial velocities
    strcpy(planets[0].name, "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].distance = 5.791e10;
    planets[0].radius = 2.4397e6;
    planets[0].xVel = 47.87 * 1000; // converting km/h to m/s
    planets[0].yVel = 0.0;
    
    strcpy(planets[1].name, "Venus");
    planets[1].mass = 4.867e24;
    planets[1].distance = 1.082e11;
    planets[1].radius = 6.0518e6;
    planets[1].xVel = 35.02 * 1000; // converting km/h to m/s
    planets[1].yVel = 0.0;
    
    strcpy(planets[2].name, "Earth");
    planets[2].mass = 5.972e24;
    planets[2].distance = 1.496e11;
    planets[2].radius = 6.371e6;
    planets[2].xVel = 29.78 * 1000; // converting km/h to m/s
    planets[2].yVel = 0.0;
    
    strcpy(planets[3].name, "Mars");
    planets[3].mass = 6.417e23;
    planets[3].distance = 2.279e11;
    planets[3].radius = 3.3895e6;
    planets[3].xVel = 24.077 * 1000; // km/h to m/s
    planets[3].yVel = 0.0;
    
    strcpy(planets[4].name, "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].distance = 7.785e11;
    planets[4].radius = 6.9911e7;
    planets[4].xVel = 13.07 * 1000; // km/h to m/s
    planets[4].yVel = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].distance = 1.429e12;
    planets[5].radius = 5.8232e7;
    planets[5].xVel = 9.69 * 1000; // km/h to m/s
    planets[5].yVel = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].distance = 2.871e12;
    planets[6].radius = 2.5362e7;
    planets[6].xVel = 6.81 * 1000; // km/h to m/s
    planets[6].yVel = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].distance = 4.495e12;
    planets[7].radius = 2.4622e7;
    planets[7].xVel = 5.43 * 1000; // km/h to m/s
    planets[7].yVel = 0.0;
}

void updatePositions(Planet *planets, double time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double r = sqrt(planets[i].xPos * planets[i].xPos + planets[i].yPos * planets[i].yPos);
        double force = (G * SUN_MASS * planets[i].mass) / (r * r);
        double ax = -force * (planets[i].xPos / r) / planets[i].mass;
        double ay = -force * (planets[i].yPos / r) / planets[i].mass;

        planets[i].xVel += ax * time;
        planets[i].yVel += ay * time;

        planets[i].xPos += planets[i].xVel * time;
        planets[i].yPos += planets[i].yVel * time;
    }
}

void printSolarSystem(Planet *planets, int step) {
    printf("Step: %d\n", step);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s, Position: (%.2e, %.2e), Velocity: (%.2f, %.2f)\n",
               planets[i].name, planets[i].xPos, planets[i].yPos, planets[i].xVel, planets[i].yVel);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    // Set initial positions relative to the Sun
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].xPos = planets[i].distance;
        planets[i].yPos = 0.0;
    }

    int steps = 365;  // simulate for 1 year
    for (int i = 0; i < steps; i++) {
        printSolarSystem(planets, i);
        updatePositions(planets, TIME_STEP);
    }

    return 0;
}