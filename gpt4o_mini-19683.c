//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define MAX_PLANETS 10
#define EPSILON 1e-10  // Small value to prevent division by zero
#define TIME_STEP 1    // seconds

typedef struct {
    char name[20];
    double mass;        // in kg
    double x, y;       // position in meters
    double vx, vy;     // velocity in m/s
} Planet;

void initializePlanets(Planet *planets, int count) {
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "Planet_%d", i + 1);
        planets[i].mass = (rand() % 100 + 1) * 1e24; // mass between 1e24 kg to 1e26 kg
        planets[i].x = (rand() % 2000 - 1000); // Random x position between -1000 and 1000 meters.
        planets[i].y = (rand() % 2000 - 1000); // Random y position between -1000 and 1000 meters.
        planets[i].vx = (rand() % 200 - 100) * 10; // Random velocity between -1000 m/s to 1000 m/s.
        planets[i].vy = (rand() % 200 - 100) * 10; // Random velocity between -1000 m/s to 1000 m/s.
    }
}

void printPlanetState(Planet *planet) {
    printf("%s | Mass: %.2e kg | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n",
           planet->name, planet->mass, planet->x, planet->y, planet->vx, planet->vy);
}

double calculateForce(Planet *p1, Planet *p2, double *fx, double *fy) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy) + EPSILON; // prevent division by zero

    double force = G * (p1->mass * p2->mass) / (distance * distance);
    
    *fx = force * (dx / distance);
    *fy = force * (dy / distance);
    
    return distance;
}

void updatePlanet(Planet *planet, double fx, double fy) {
    planet->vx += fx / planet->mass * TIME_STEP;
    planet->vy += fy / planet->mass * TIME_STEP;

    planet->x += planet->vx * TIME_STEP;
    planet->y += planet->vy * TIME_STEP;
}

void simulate(Planet *planets, int count) {
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            double fx, fy;
            calculateForce(&planets[i], &planets[j], &fx, &fy);
            updatePlanet(&planets[i], fx, fy);
            updatePlanet(&planets[j], -fx, -fy); // Newton's third law
        }
    }
}

int main() {
    int numPlanets = 5;
    Planet planets[MAX_PLANETS];

    initializePlanets(planets, numPlanets);

    for (int t = 0; t < 10; t++) { // Simulate for 10 time steps
        printf("Time Step: %d\n", t + 1);
        for (int i = 0; i < numPlanets; i++) {
            printPlanetState(&planets[i]);
        }
        simulate(planets, numPlanets);
        printf("\n");
    }

    return 0;
}