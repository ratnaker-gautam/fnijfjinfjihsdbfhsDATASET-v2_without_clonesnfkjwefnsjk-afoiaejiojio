//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIZE 1000
#define GRAVITY 0.1
#define DELTA_TIME 0.01

// Define the planet structure
typedef struct {
    double x, y, vx, vy;
} Planet;

// Initialize the planet positions
Planet planets[SIZE];

void initPlanets() {
    int i;
    for (i = 0; i < SIZE; i++) {
        planets[i].x = rand() % SIZE;
        planets[i].y = rand() % SIZE;
        planets[i].vx = rand() % 2 - 1;
        planets[i].vy = rand() % 2 - 1;
    }
}

// Calculate the force between two planets
double calculateForce(Planet p1, Planet p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double distance = sqrt(dx * dx + dy * dy);
    return GRAVITY * distance * (dx / distance) * (dy / distance);
}

// Update the position and velocity of a planet
void updatePlanet(Planet *p, double dt) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (i!= p - planets) {
            double force = calculateForce(*p, planets[i]);
            double fx = force * planets[i].x - p->x;
            double fy = force * planets[i].y - p->y;
            p->vx += fx * dt;
            p->vy += fy * dt;
        }
    }
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

// Print the planet positions
void printPlanets() {
    int i;
    for (i = 0; i < SIZE; i++) {
        printf("Planet %d: (%d, %d)\n", i, planets[i].x, planets[i].y);
    }
}

int main() {
    srand(time(NULL));
    initPlanets();

    int i;
    for (i = 0; i < 1000; i++) {
        updatePlanet(&planets[0], DELTA_TIME);
        printPlanets();
    }

    return 0;
}