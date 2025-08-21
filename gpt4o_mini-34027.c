//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 0.1 // time step for simulation
#define MAX_PLANETS 10

typedef struct {
    char name[20];
    double mass; // in kg
    double posX; // position in meters
    double posY; // position in meters
    double velX; // velocity in m/s
    double velY; // velocity in m/s
} Planet;

int planetCount = 0;
Planet planets[MAX_PLANETS];

void addPlanet(char* name, double mass, double posX, double posY, double velX, double velY) {
    if (planetCount < MAX_PLANETS) {
        Planet newPlanet;
        snprintf(newPlanet.name, sizeof(newPlanet.name), "%s", name);
        newPlanet.mass = mass;
        newPlanet.posX = posX;
        newPlanet.posY = posY;
        newPlanet.velX = velX;
        newPlanet.velY = velY;
        planets[planetCount++] = newPlanet;
    } else {
        printf("Maximum number of planets reached.\n");
    }
}

void updateGravitationalForces() {
    for (int i = 0; i < planetCount; i++) {
        double totalForceX = 0.0;
        double totalForceY = 0.0;

        for (int j = 0; j < planetCount; j++) {
            if (i != j) {
                double dx = planets[j].posX - planets[i].posX;
                double dy = planets[j].posY - planets[i].posY;
                double distance = sqrt(dx * dx + dy * dy);
                
                // Avoid division by zero
                if (distance > 0) {
                    double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                    totalForceX += force * (dx / distance); // force component in x direction
                    totalForceY += force * (dy / distance); // force component in y direction
                }
            }
        }

        // Update velocity based on total gravitational forces
        planets[i].velX += (totalForceX / planets[i].mass) * TIME_STEP;
        planets[i].velY += (totalForceY / planets[i].mass) * TIME_STEP;
    }
}

void updatePositions() {
    for (int i = 0; i < planetCount; i++) {
        planets[i].posX += planets[i].velX * TIME_STEP;
        planets[i].posY += planets[i].velY * TIME_STEP;
    }
}

void printPlanetStates() {
    for (int i = 0; i < planetCount; i++) {
        printf("Planet %s: Position(%.2f, %.2f) Velocity(%.2f, %.2f)\n",
               planets[i].name, planets[i].posX, planets[i].posY, planets[i].velX, planets[i].velY);
    }
}

int main() {
    addPlanet("Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0);
    addPlanet("Moon", 7.348e22, 384400000, 0.0, 0.0, 1022.0); // Initial velocity of Moon
    
    for (int i = 0; i < 100; i++) { // run the simulation for 100 steps
        printf("Step %d:\n", i + 1);
        updateGravitationalForces();
        updatePositions();
        printPlanetStates();
        usleep(100000); // small delay for readability
    }

    return 0;
}