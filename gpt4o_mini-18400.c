//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <time.h>

#define NUM_PLANETS 10
#define G 6.67430e-11 // Gravitational constant

typedef struct {
    char name[20];
    double mass;        // in kg
    double radius;      // in meters
    double posX;        // x position in meters
    double posY;        // y position in meters
    double velX;        // velocity in x direction
    double velY;        // velocity in y direction
} Planet;

Planet planets[NUM_PLANETS];

void setupPlanets() {
    const char* planetNames[NUM_PLANETS] = {
        "Neon", "Circuitus", "Rust", "Vapor", "Nimbus", 
        "Echo", "Graphite", "Cipher", "Quantum", "Holo"
    };
    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", planetNames[i]);
        planets[i].mass = (rand() % 100 + 1) * 1e24; // random mass
        planets[i].radius = (rand() % 200 + 1) * 1e6; // random radius
        planets[i].posX = (rand() % 2000 - 1000) * 1e3; // random position
        planets[i].posY = (rand() % 2000 - 1000) * 1e3; // random position
        planets[i].velX = (rand() % 200 - 100) * 1e3; // random velocity
        planets[i].velY = (rand() % 200 - 100) * 1e3; // random velocity
    }
}

void printPlanetInfo() {
    printf("--- Planetary Data ---\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Name: %s, Mass: %.2e kg, Radius: %.2e m, Position: (%.2f, %.2f) m\n",
            planets[i].name, planets[i].mass, planets[i].radius, planets[i].posX, planets[i].posY);
    }
    printf("----------------------\n");
}

double calculateGravity(Planet *p1, Planet *p2) {
    double distance = sqrt(pow(p2->posX - p1->posX, 2) + pow(p2->posY - p1->posY, 2));
    if (distance == 0) return 0; // Prevent division by zero
    return (G * p1->mass * p2->mass) / (distance * distance);
}

void updateOrbit(double timeStep) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double totalForceX = 0;
        double totalForceY = 0;

        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double force = calculateGravity(&planets[i], &planets[j]);
                double angle = atan2(planets[j].posY - planets[i].posY, planets[j].posX - planets[i].posX);
                totalForceX += force * cos(angle);
                totalForceY += force * sin(angle);
            }
        }
        
        // Update velocities
        planets[i].velX += (totalForceX / planets[i].mass) * timeStep;
        planets[i].velY += (totalForceY / planets[i].mass) * timeStep;

        // Update positions
        planets[i].posX += planets[i].velX * timeStep;
        planets[i].posY += planets[i].velY * timeStep;
    }
}

int main() {
    srand(time(NULL));
    setupPlanets();
    
    double timeStep = 1; // seconds
    int simulationTime = 100; // total time to simulate in seconds

    printPlanetInfo();
    
    for (int t = 0; t < simulationTime; t++) {
        printf("----- Simulation Time: %d seconds -----\n", t);
        updateOrbit(timeStep);
        printPlanetInfo();
        sleep(1); // Sleep for a second to simulate time progression
    }
    
    return 0;
}