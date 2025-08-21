//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 6.674e-11
#define PI 3.14159265358979323846
#define STEP 0.01
#define MAX_STEPS 1000000

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double ax;
    double ay;
} Planet;

void init_planet(Planet* planet) {
    double theta = 2.0 * PI * rand() / RAND_MAX;
    planet->x = 1.0 + 0.1 * cos(theta);
    planet->y = 1.0 + 0.1 * sin(theta);
    planet->vx = -0.1 * sin(theta);
    planet->vy = -0.1 * cos(theta);
    planet->ax = planet->vy;
    planet->ay = -planet->vx;
}

void update_planet(Planet* planet) {
    planet->x += planet->vx * STEP;
    planet->y += planet->vy * STEP;
    planet->vx += planet->ax * STEP;
    planet->vy += planet->ay * STEP;
    planet->ax = planet->vy;
    planet->ay = -planet->vx;
}

int main() {
    srand(time(NULL));
    Planet planet;
    init_planet(&planet);

    int steps = 0;
    while (steps < MAX_STEPS && planet.y > 0.1) {
        update_planet(&planet);
        steps++;
    }

    printf("Planet landed after %d steps.\n", steps);
    return 0;
}