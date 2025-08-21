//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MAX_PLANETS 10

typedef struct {
    double x, y, vx, vy, mass;
    char name[20];
} Planet;

void initializePlanets(Planet planets[]) {
    int i;
    for (i = 0; i < MAX_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i + 1);
        planets[i].x = (double) rand() / RAND_MAX * 100;
        planets[i].y = (double) rand() / RAND_MAX * 100;
        planets[i].vx = (double) rand() / RAND_MAX * 2 - 1;
        planets[i].vy = (double) rand() / RAND_MAX * 2 - 1;
        planets[i].mass = (double) rand() / RAND_MAX * 5 + 5;
    }
}

void printPlanets(Planet planets[]) {
    int i;
    for (i = 0; i < MAX_PLANETS; i++) {
        printf("%s: (%lf, %lf) vx=%lf vy=%lf m=%lf\n", planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy, planets[i].mass);
    }
}

void updatePlanet(Planet *planet, Planet *other, double dt) {
    double dx = other->x - planet->x;
    double dy = other->y - planet->y;
    double r = sqrt(dx * dx + dy * dy);

    double force_x = (other->mass * dx) / (r * r);
    double force_y = (other->mass * dy) / (r * r);

    planet->vx += force_x * dt;
    planet->vy += force_y * dt;
}

void simulateGravity(Planet planets[]) {
    int i, j;
    for (i = 0; i < MAX_PLANETS; i++) {
        for (j = i + 1; j < MAX_PLANETS; j++) {
            updatePlanet(&planets[i], &planets[j], 0.01);
        }
    }
}

int main() {
    srand(time(NULL));

    Planet planets[MAX_PLANETS];
    initializePlanets(planets);

    int steps = 1000;
    printf("Initial configuration:\n");
    printPlanets(planets);

    for (int i = 0; i < steps; i++) {
        simulateGravity(planets);
    }

    printf("\nFinal configuration after %d steps:\n", steps);
    printPlanets(planets);

    return 0;
}