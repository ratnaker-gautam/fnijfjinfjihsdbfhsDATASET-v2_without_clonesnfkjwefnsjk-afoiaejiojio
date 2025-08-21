//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PLANETS 10
#define WIDTH 1000
#define HEIGHT 1000

typedef struct {
    double x, y, mass, velocity_x, velocity_y;
} Planet;

void init_planets(Planet planets[]) {
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].x = (WIDTH * (rand() / (RAND_MAX + 1.0))) / 2;
        planets[i].y = (HEIGHT * (rand() / (RAND_MAX + 1.0))) / 2;
        planets[i].mass = (10 + rand() % 30) / 10.0;
        planets[i].velocity_x = 0;
        planets[i].velocity_y = 0;
    }
}

void gravity(Planet planets[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double distance = sqrt(dx * dx + dy * dy);
            double force = planets[i].mass * planets[j].mass / (distance * distance);

            planets[i].x -= force * dx / distance;
            planets[i].y -= force * dy / distance;
            planets[j].x += force * dx / distance;
            planets[j].y += force * dy / distance;
        }
    }
}

int main() {
    srand(time(NULL));

    Planet planets[MAX_PLANETS];
    init_planets(planets);

    double dt = 0.01;
    int steps = 100000;

    printf("Planet positions at each step:\n");
    for (int step = 0; step <= steps; step++) {
        gravity(planets, MAX_PLANETS);
        printf("%.3f, %.3f ", planets[0].x, planets[0].y);
        for (int i = 1; i < MAX_PLANETS; i++) {
            printf("%.3f, %.3f ", planets[i].x, planets[i].y);
        }
        printf("\n");

        for (int i = 0; i < MAX_PLANETS; i++) {
            planets[i].velocity_x += planets[i].x * dt;
            planets[i].velocity_y += planets[i].y * dt;
            planets[i].x += planets[i].velocity_x * dt;
            planets[i].y += planets[i].velocity_y * dt;
        }
    }

    return 0;
}