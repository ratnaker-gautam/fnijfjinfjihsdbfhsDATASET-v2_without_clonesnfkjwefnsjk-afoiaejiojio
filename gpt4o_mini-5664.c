//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 5  // Number of planets
#define TIME_STEP 1    // Time interval for simulation
#define SCALE 1e10     // Scale factor for visualization

typedef struct {
    char name[20];
    double mass;       // in kg
    double posX;      // x position
    double posY;      // y position
    double velX;      // x velocity
    double velY;      // y velocity
} Planet;

void initializePlanets(Planet planets[]) {
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].mass = 3.285e23; planets[0].posX = 0; planets[0].posY = 0; planets[0].velX = 0; planets[0].velY = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].mass = 4.867e24; planets[1].posX = 1 * SCALE; planets[1].posY = 0; planets[1].velX = 0; planets[1].velY = 35.02e3;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].mass = 5.972e24; planets[2].posX = 1.5 * SCALE; planets[2].posY = 0; planets[2].velX = 0; planets[2].velY = 29.78e3;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].mass = 6.417e23; planets[3].posX = 2 * SCALE; planets[3].posY = 0; planets[3].velX = 0; planets[3].velY = 24.077e3;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].mass = 1.898e27; planets[4].posX = 3 * SCALE; planets[4].posY = 0; planets[4].velX = 0; planets[4].velY = 13.07e3;
}

void updateVelocity(Planet *p1, Planet *p2) {
    double dx = p2->posX - p1->posX;
    double dy = p2->posY - p1->posY;
    double distance = sqrt(dx * dx + dy * dy);
    double force = (G * p1->mass * p2->mass) / (distance * distance);

    double accX = force / p1->mass * (dx / distance);
    double accY = force / p1->mass * (dy / distance);

    p1->velX += accX * TIME_STEP;
    p1->velY += accY * TIME_STEP;
}

void updatePosition(Planet *p) {
    p->posX += p->velX * TIME_STEP;
    p->posY += p->velY * TIME_STEP;
}

void printSimulation(const Planet planets[]) {
    printf("\n==================================\n");
    printf("   Planet Gravity Simulation\n");
    printf("==================================\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n",
               planets[i].name, planets[i].posX, planets[i].posY, planets[i].velX, planets[i].velY);
    }
    printf("==================================\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int step = 0; step < 100; step++) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    updateVelocity(&planets[i], &planets[j]);
                }
            }
        }

        for (int i = 0; i < NUM_PLANETS; i++) {
            updatePosition(&planets[i]);
        }

        printSimulation(planets);
        usleep(500000); // Sleep for half a second
    }

    return 0;
}