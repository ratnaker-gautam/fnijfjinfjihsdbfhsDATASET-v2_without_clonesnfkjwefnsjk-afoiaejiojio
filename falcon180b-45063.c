//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 9
#define GRAVITY_CONSTANT 6.674e-11
#define TIME_STEP 0.01
#define DAYS_PER_YEAR 365.25
#define PLANET_RADIUS 100
#define PLANET_MASS 1
#define SUN_MASS 1000
#define SUN_RADIUS 1000

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double ax;
    double ay;
    double mass;
} planet;

void init_planets(planet* planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double angle = 2 * M_PI * i / NUM_PLANETS;
        double radius = SUN_RADIUS + i * (SUN_RADIUS - PLANET_RADIUS);
        planets[i].x = radius * cos(angle);
        planets[i].y = radius * sin(angle);
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].ax = 0;
        planets[i].ay = 0;
        planets[i].mass = PLANET_MASS;
    }
}

void update_planets(planet* planets, double dt) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double dx = planets[i].x - SUN_RADIUS;
        double dy = planets[i].y - SUN_RADIUS;
        double r = sqrt(dx * dx + dy * dy);
        double ax = GRAVITY_CONSTANT * SUN_MASS * planets[i].mass / (r * r);
        planets[i].ax = ax * dx / r;
        planets[i].ay = ax * dy / r;
        planets[i].vx += planets[i].ax * dt;
        planets[i].vy += planets[i].ay * dt;
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

void draw_planets(planet* planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: x = %.2f, y = %.2f, vx = %.2f, vy = %.2f\n", i, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

int main() {
    srand(time(NULL));
    planet planets[NUM_PLANETS];
    init_planets(planets);

    printf("Initial positions:\n");
    draw_planets(planets);

    double dt = TIME_STEP;
    double t = 0;
    while (t < DAYS_PER_YEAR) {
        t += dt;
        update_planets(planets, dt);
        printf("Time = %.2f days:\n", t / DAYS_PER_YEAR);
        draw_planets(planets);
    }

    return 0;
}