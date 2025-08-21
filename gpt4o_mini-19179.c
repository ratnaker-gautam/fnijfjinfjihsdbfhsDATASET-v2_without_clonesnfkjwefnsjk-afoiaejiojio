//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: irregular
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265
#define NUM_PLANETS 5

typedef struct {
    char name[20];
    double mass; // in kg
    double x;    // position in meters
    double y;    // position in meters
    double vx;   // velocity in x direction
    double vy;   // velocity in y direction
} Planet;

void initPlanets(Planet planets[]) {
    snprintf(planets[0].name, sizeof(planets[0].name), "Earth");
    planets[0].mass = 5.972e24;
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Mars");
    planets[1].mass = 6.417e23;
    planets[1].x = 2 * 1.496e11; // 2 AU
    planets[1].y = 0;
    planets[1].vx = 0;
    planets[1].vy = 24000; // approx. orbital speed in m/s

    snprintf(planets[2].name, sizeof(planets[2].name), "Venus");
    planets[2].mass = 4.867e24;
    planets[2].x = 1.082e11; // 0.724 AU
    planets[2].y = 0;
    planets[2].vx = 0;
    planets[2].vy = 35000; // approx. orbital speed in m/s

    snprintf(planets[3].name, sizeof(planets[3].name), "Jupiter");
    planets[3].mass = 1.898e27;
    planets[3].x = 7.785e11; // 5.2 AU
    planets[3].y = 0;
    planets[3].vx = 0;
    planets[3].vy = 13000; // approximate orbital speed in m/s

    snprintf(planets[4].name, sizeof(planets[4].name), "Saturn");
    planets[4].mass = 5.683e26;
    planets[4].x = 1.429e12; // 9.58 AU
    planets[4].y = 0;
    planets[4].vx = 0;
    planets[4].vy = 9700; // approximate orbital speed in m/s
}

void computeGravitationalForce(Planet *p1, Planet *p2, double *fx, double *fy) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);
    if (distance == 0) return;
    double force = (G * p1->mass * p2->mass) / (distance * distance);
    *fx += force * (dx / distance);
    *fy += force * (dy / distance);
}

void updateVelocity(Planet *planet, double ax, double ay, double dt) {
    planet->vx += ax * dt;
    planet->vy += ay * dt;
}

void updatePosition(Planet *planet, double dt) {
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
}

void simulateStep(Planet planets[]) {
    double fx[NUM_PLANETS] = {0};
    double fy[NUM_PLANETS] = {0};
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                computeGravitationalForce(&planets[i], &planets[j], &fx[i], &fy[i]);
            }
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        double ax = fx[i] / planets[i].mass;
        double ay = fy[i] / planets[i].mass;
        updateVelocity(&planets[i], ax, ay, 1.0); // use 1-second time step
        updatePosition(&planets[i], 1.0);
    }
}

void printPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: (%.2e, %.2e) m\n", planets[i].name, planets[i].x, planets[i].y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initPlanets(planets);

    for (int t = 0; t < 100; t++) {
        printf("Time: %d seconds\n", t);
        printPositions(planets);
        simulateStep(planets);
    }
    return 0;
}