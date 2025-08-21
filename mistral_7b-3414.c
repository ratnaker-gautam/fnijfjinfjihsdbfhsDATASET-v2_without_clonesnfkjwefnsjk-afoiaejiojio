//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MAX_PLANETS 10

typedef struct {
    double x, y, vx, vy, mass;
} Planet;

void init_planets(Planet planets[], double gravity) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].x = (i + 0.5) * 10;
        planets[i].y = 0;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].mass = (i + 1) * 5;

        for (int j = 0; j < i; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double distance = sqrt(dx * dx + dy * dy);
            double force = gravity * planets[i].mass * planets[j].mass / (distance * distance);

            planets[i].vx += (dx < 0 ? -1 : 1) * force / distance;
            planets[i].vy += (dy < 0 ? -1 : 1) * force / distance;
            planets[j].vx += (dx < 0 ? 1 : -1) * force / distance;
            planets[j].vy += (dy < 0 ? 1 : -1) * force / distance;
        }
    }
}

void update_planets(Planet planets[], double dt, double gravity) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;

        planets[i].vy += planets[i].mass * gravity * dt;
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    double gravity = 0.01;
    double dt = 0.01;

    init_planets(planets, gravity);

    for (int i = 0; i < 1000; i++) {
        update_planets(planets, dt, gravity);

        for (int j = 0; j < MAX_PLANETS; j++) {
            printf("Planet %d: x=%.2f, y=%.2f, vx=%.2f, vy=%.2f\n", j, planets[j].x, planets[j].y, planets[j].vx, planets[j].vy);
        }
        fflush(stdout);
        sleep(0.01);
    }

    return 0;
}