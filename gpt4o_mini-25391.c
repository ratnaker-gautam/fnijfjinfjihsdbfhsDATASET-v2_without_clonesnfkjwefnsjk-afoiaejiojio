//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5
#define TIME_STEP 1 // seconds
#define TOTAL_TIME 100 // seconds

typedef struct {
    double mass; // in kilograms
    double posX; // position on X axis
    double posY; // position on Y axis
    double velX; // velocity on X axis
    double velY; // velocity on Y axis
} Planet;

void initializePlanets(Planet planets[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = (rand() % 10 + 1) * 1e24; // random mass 1e24 - 1e25 kg
        planets[i].posX = (rand() % 2000) - 1000; // random position between -1000 to 1000
        planets[i].posY = (rand() % 2000) - 1000; // random position between -1000 to 1000
        planets[i].velX = (rand() % 20) - 10; // random velocity between -10 to 10
        planets[i].velY = (rand() % 20) - 10; // random velocity between -10 to 10
    }
}

void printPlanets(Planet planets[], int timeStep) {
    printf("Time: %d seconds\n", timeStep);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: Mass: %.2e kg, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n", 
               i, planets[i].mass, planets[i].posX, planets[i].posY, 
               planets[i].velX, planets[i].velY);
    }
    printf("\n");
}

void updateVelocities(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].posX - planets[i].posX;
                double dy = planets[j].posY - planets[i].posY;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance > 0) {
                    double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                    double accelerationX = force * dx / (distance * planets[i].mass);
                    double accelerationY = force * dy / (distance * planets[i].mass);
                    planets[i].velX += accelerationX * TIME_STEP;
                    planets[i].velY += accelerationY * TIME_STEP;
                }
            }
        }
    }
}

void updatePositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].posX += planets[i].velX * TIME_STEP;
        planets[i].posY += planets[i].velY * TIME_STEP;
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int t = 0; t <= TOTAL_TIME; t += TIME_STEP) {
        printPlanets(planets, t);
        updateVelocities(planets);
        updatePositions(planets);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}