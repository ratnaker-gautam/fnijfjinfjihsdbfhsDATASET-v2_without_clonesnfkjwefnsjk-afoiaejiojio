//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PLANET_COUNT 10
#define GRAVITY_CONSTANT 0.00001
#define TIME_STEP 0.1

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double mass;
} Planet;

void init_planet(Planet* planet, int index) {
    planet->x = rand() % 1000 - 500;
    planet->y = rand() % 1000 - 500;
    planet->vx = (rand() % 1000 - 500) / 100;
    planet->vy = (rand() % 1000 - 500) / 100;
    planet->mass = rand() % 1000;
}

void simulate_planet(Planet* planet) {
    planet->x += planet->vx * TIME_STEP;
    planet->y += planet->vy * TIME_STEP;
}

void update_velocity(Planet* planetA, Planet* planetB) {
    double dx = planetB->x - planetA->x;
    double dy = planetB->y - planetA->y;
    double distance = sqrt(dx * dx + dy * dy);
    double acceleration = GRAVITY_CONSTANT * planetB->mass / (distance * distance);
    planetA->vx += acceleration * dx;
    planetA->vy += acceleration * dy;
}

void update_velocity_for_all_planets(Planet* planets, int count) {
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            update_velocity(&planets[i], &planets[j]);
        }
    }
}

int main() {
    srand(time(NULL));
    Planet planets[PLANET_COUNT];
    for (int i = 0; i < PLANET_COUNT; i++) {
        init_planet(&planets[i], i);
    }

    while (1) {
        for (int i = 0; i < PLANET_COUNT; i++) {
            simulate_planet(&planets[i]);
        }
        update_velocity_for_all_planets(planets, PLANET_COUNT);
        for (int i = 0; i < PLANET_COUNT; i++) {
            printf("Planet %d: (%d, %d)\n", i, planets[i].x, planets[i].y);
        }
        fflush(stdout);
        sleep(1);
    }

    return 0;
}