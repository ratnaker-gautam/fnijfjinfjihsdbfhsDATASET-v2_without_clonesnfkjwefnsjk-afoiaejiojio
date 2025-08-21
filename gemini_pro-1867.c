//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67e-11
#define MAX_PLANETS 100
#define PLANET_RADIUS 1e6
#define TIME_STEP 1e3
#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 1000

struct planet {
    double mass;
    double x, y;
    double vx, vy;
};

void update(struct planet *planets, int num_planets, double time_step) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double distance = sqrt(dx * dx + dy * dy);
            double force = G * planets[i].mass * planets[j].mass / (distance * distance);
            double fx = force * dx / distance;
            double fy = force * dy / distance;
            planets[i].vx += fx / planets[i].mass * time_step;
            planets[i].vy += fy / planets[i].mass * time_step;
            planets[j].vx -= fx / planets[j].mass * time_step;
            planets[j].vy -= fy / planets[j].mass * time_step;
        }
    }
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * time_step;
        planets[i].y += planets[i].vy * time_step;
    }
}

void draw(struct planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        int x = planets[i].x / PLANET_RADIUS * SCREEN_WIDTH;
        int y = planets[i].y / PLANET_RADIUS * SCREEN_HEIGHT;
        printf("  *  ");
        for (int j = 0; j < x; j++) printf(" ");
        printf("*");
        for (int j = 0; j < SCREEN_WIDTH - x - 2; j++) printf(" ");
        printf("*\n");
        for (int j = 0; j < y; j++) printf("     \n");
    }
}

int main() {
    int num_planets = 3;
    struct planet planets[MAX_PLANETS];

    planets[0].mass = 1e24;
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;

    planets[1].mass = 1e23;
    planets[1].x = 1e10;
    planets[1].y = 0;
    planets[1].vx = 0;
    planets[1].vy = 1e3;

    planets[2].mass = 1e22;
    planets[2].x = -1e10;
    planets[2].y = 0;
    planets[2].vx = 0;
    planets[2].vy = -1e3;

    for (double time = 0; time < 1e6; time += TIME_STEP) {
        update(planets, num_planets, TIME_STEP);
        draw(planets, num_planets);
        printf("\n");
    }

    return 0;
}