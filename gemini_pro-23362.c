//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PLANET_COUNT 10
#define PLANET_MAX_RADIUS 100000.0
#define PLANET_MIN_RADIUS 10000.0
#define PLANET_MAX_MASS 1000000000000000000.0
#define PLANET_MIN_MASS 100000000000000000.0
#define PLANET_MAX_VX 10000.0
#define PLANET_MIN_VX -10000.0
#define PLANET_MAX_VY 10000.0
#define PLANET_MIN_VY -10000.0
#define G 6.67408e-11

typedef struct {
    char name[32];
    double radius;
    double mass;
    double x;
    double y;
    double vx;
    double vy;
    double ax;
    double ay;
} Planet;

Planet planets[PLANET_COUNT];

void initPlanets() {
    for (int i = 0; i < PLANET_COUNT; i++) {
        strcpy(planets[i].name, "Planet ");
        char buf[10];
        sprintf(buf, "%d", i);
        strcat(planets[i].name, buf);

        planets[i].radius = (double)rand() / (double)RAND_MAX * (PLANET_MAX_RADIUS - PLANET_MIN_RADIUS) + PLANET_MIN_RADIUS;
        planets[i].mass = (double)rand() / (double)RAND_MAX * (PLANET_MAX_MASS - PLANET_MIN_MASS) + PLANET_MIN_MASS;
        planets[i].x = (double)rand() / (double)RAND_MAX * 2 * PLANET_MAX_RADIUS - PLANET_MAX_RADIUS;
        planets[i].y = (double)rand() / (double)RAND_MAX * 2 * PLANET_MAX_RADIUS - PLANET_MAX_RADIUS;
        planets[i].vx = (double)rand() / (double)RAND_MAX * (PLANET_MAX_VX - PLANET_MIN_VX) + PLANET_MIN_VX;
        planets[i].vy = (double)rand() / (double)RAND_MAX * (PLANET_MAX_VY - PLANET_MIN_VY) + PLANET_MIN_VY;
    }
}

void calculateForces() {
    for (int i = 0; i < PLANET_COUNT; i++) {
        planets[i].ax = 0.0;
        planets[i].ay = 0.0;
        for (int j = 0; j < PLANET_COUNT; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double r = sqrt(dx * dx + dy * dy);
                double f = G * planets[i].mass * planets[j].mass / (r * r);
                planets[i].ax += f * dx / r;
                planets[i].ay += f * dy / r;
            }
        }
    }
}

void updatePositions() {
    for (int i = 0; i < PLANET_COUNT; i++) {
        planets[i].x += planets[i].vx;
        planets[i].y += planets[i].vy;
        planets[i].vx += planets[i].ax;
        planets[i].vy += planets[i].ay;
    }
}

void printPlanets() {
    for (int i = 0; i < PLANET_COUNT; i++) {
        printf("%s: (%.2f, %.2f) (%.2f, %.2f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
    printf("\n");
}

int main() {
    initPlanets();

    for (int i = 0; i < 1000; i++) {
        calculateForces();
        updatePositions();
        printPlanets();
    }

    return 0;
}