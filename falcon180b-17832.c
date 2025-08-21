//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define GRAVITY_CONSTANT 6.674e-11
#define TIME_STEP 0.001

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
    float mass;
} Planet;

int main() {
    srand(time(NULL));

    // Initialize planets
    Planet planets[MAX_PLANETS];
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].vx = (float)rand() / RAND_MAX * 10 - 5;
        planets[i].vy = (float)rand() / RAND_MAX * 10 - 5;
        planets[i].mass = (float)rand() / RAND_MAX * 100;
    }

    // Simulate gravity
    for (int i = 0; i < MAX_PLANETS; i++) {
        for (int j = 0; j < MAX_PLANETS; j++) {
            if (i!= j) {
                float dx = planets[j].x - planets[i].x;
                float dy = planets[j].y - planets[i].y;
                float r = sqrt(dx * dx + dy * dy);
                float f = GRAVITY_CONSTANT * planets[i].mass * planets[j].mass / (r * r);
                planets[i].vx += dx * f * TIME_STEP;
                planets[i].vy += dy * f * TIME_STEP;
                planets[j].vx -= dx * f * TIME_STEP;
                planets[j].vy -= dy * f * TIME_STEP;
            }
        }
    }

    // Update positions
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
    }

    // Print results
    printf("Planet positions:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%.2f, %.2f\n", planets[i].x, planets[i].y);
    }

    return 0;
}