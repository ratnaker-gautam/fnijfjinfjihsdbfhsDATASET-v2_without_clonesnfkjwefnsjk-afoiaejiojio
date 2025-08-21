//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>
#include <time.h>

#define PLANET_COUNT 5
#define TIME_STEP 0.1
#define GRAVITY_CONSTANT 6.67430e-11
#define SPACE_SIZE 1000

typedef struct {
    char name[20];
    double mass; // in kg
    double x, y; // coordinates
    double vx, vy; // velocity
} Planet;

void init_planets(Planet *planets) {
    const char *names[PLANET_COUNT] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter"};
    for (int i = 0; i < PLANET_COUNT; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].mass = (i + 1) * 3e24; // Arbitrary mass
        planets[i].x = rand() % SPACE_SIZE;
        planets[i].y = rand() % SPACE_SIZE;
        planets[i].vx = (rand() % 50) - 25; // Random velocity
        planets[i].vy = (rand() % 50) - 25;
    }
}

void print_planets(Planet *planets) {
    printf("The astral ballet unfolds. Here they dance:\n");
    for (int i = 0; i < PLANET_COUNT; i++) {
        printf("Planet: %-10s Mass: %.2e kg Position: (%.2f, %.2f) Velocity: (%.2f, %.2f)\n",
               planets[i].name, planets[i].mass, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}

void update_velocities(Planet *planets) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        for (int j = 0; j < PLANET_COUNT; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance > 0) {
                    double force = (GRAVITY_CONSTANT * planets[i].mass * planets[j].mass) / (distance * distance);
                    planets[i].vx += (force / planets[i].mass) * (dx / distance) * TIME_STEP;
                    planets[i].vy += (force / planets[i].mass) * (dy / distance) * TIME_STEP;
                }
            }
        }
    }
}

void update_positions(Planet *planets) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;

        // Wrap around the edges of space
        if (planets[i].x < 0) planets[i].x += SPACE_SIZE;
        if (planets[i].x >= SPACE_SIZE) planets[i].x -= SPACE_SIZE;
        if (planets[i].y < 0) planets[i].y += SPACE_SIZE;
        if (planets[i].y >= SPACE_SIZE) planets[i].y -= SPACE_SIZE;
    }
}

int main() {
    srand(time(NULL));
    Planet planets[PLANET_COUNT];

    init_planets(planets);

    printf("The cosmic spectacle begins!\n");
    while (1) {
        print_planets(planets);
        update_velocities(planets);
        update_positions(planets);
        usleep(500000); // Half a second of cosmic peace
        printf("\n");
    }
    
    return 0;
}