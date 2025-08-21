//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant
#define PI 3.14159
#define NUM_PLANETS 5
#define NUM_STEPS 1000

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

void initPlanets(Planet* planets) {
    srand(time(NULL));
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].mass = rand() % 1000;
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        planets[i].vy = (double)rand() / RAND_MAX * 10 - 5;
    }
}

void updatePositions(Planet* planets, int numPlanets, double dt) {
    for (int i = 0; i < numPlanets; i++) {
        double ax = 0, ay = 0;
        for (int j = 0; j < numPlanets; j++) {
            if (i!= j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double r = sqrt(dx*dx + dy*dy);
                ax += dx / r * G * planets[j].mass;
                ay += dy / r * G * planets[j].mass;
            }
        }
        planets[i].vx += ax * dt;
        planets[i].vy += ay * dt;
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

void drawPlanets(Planet* planets, int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        printf("%.2f %.2f\n", planets[i].x, planets[i].y);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initPlanets(planets);

    double dt = 1;
    for (int i = 0; i < NUM_STEPS; i++) {
        updatePositions(planets, NUM_PLANETS, dt);
        drawPlanets(planets, NUM_PLANETS);
    }

    return 0;
}