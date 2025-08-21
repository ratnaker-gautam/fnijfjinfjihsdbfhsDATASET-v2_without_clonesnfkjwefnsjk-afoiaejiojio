//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define NUM_PLANETS 5

typedef struct {
    double x, y, mass, velocity_x, velocity_y;
} planet;

double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

void gravity_force(planet* p1, planet* p2, double g) {
    double dx = p1->x - p2->x, dy = p1->y - p2->y, d, fx, fy;
    d = distance(dx, dy, 0, 0);
    fx = (p2->mass * dx) / (d * d);
    fy = (p2->mass * dy) / (d * d);

    p1->velocity_x += fx;
    p1->velocity_y += fy;
}

void update_position(planet* planet, double dt) {
    planet->x += planet->velocity_x * dt;
    planet->y += planet->velocity_y * dt;
}

int main() {
    planet planets[NUM_PLANETS];
    int i, j;
    double g = 6.67430e-11;
    double dt = 0.01;

    for (i = 0; i < NUM_PLANETS; i++) {
        printf("Initial position of planet %d:\n", i + 1);
        printf("x = %.2f, y = %.2f\n", planets[i].x, planets[i].y);
        planets[i].mass = pow(2.0, i) * 5.5e22; // Mass of each planet
        planets[i].x = (i % 2 == 0) ? (i + 1) * 1.2 : -(i + 1) * 1.2; // Initial x position
        planets[i].y = (i % 2 == 0) ? (i + 1) : -(i + 1); // Initial y position
        planets[i].velocity_x = 0.0;
        planets[i].velocity_y = 0.0;
    }

    for (int step = 0; step < 5000; step++) {
        for (i = 0; i < NUM_PLANETS - 1; i++) {
            for (j = i + 1; j < NUM_PLANETS; j++) {
                gravity_force(&planets[i], &planets[j], g);
            }
        }

        for (i = 0; i < NUM_PLANETS; i++) {
            update_position(&planets[i], dt);
        }

        if (step % 100 == 0) {
            printf("\nStep %d:\n", step);
            for (i = 0; i < NUM_PLANETS; i++) {
                printf("Planet %d: x = %.2f, y = %.2f, mass = %.2e\n", i + 1, planets[i].x, planets[i].y, planets[i].mass);
            }
            printf("\n");
        }
    }

    return 0;
}