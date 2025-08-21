//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: systematic
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>
#define PI 3.14159265358979323846
#define M_PI 3.14159265358979323846
#define G 6.67430e-11
#define AU 1.496e11

typedef struct {
    float x;
    float y;
    float z;
    float vx;
    float vy;
    float vz;
} planet_t;

typedef struct {
    planet_t earth;
    planet_t mars;
    planet_t jupiter;
} solar_system_t;

void initialize_planets(solar_system_t *ss) {
    ss->earth.x = 0;
    ss->earth.y = 0;
    ss->earth.z = 0;
    ss->earth.vx = 0;
    ss->earth.vy = 0;
    ss->earth.vz = 0;

    ss->mars.x = 1.523e11;
    ss->mars.y = 0;
    ss->mars.z = 0;
    ss->mars.vx = 0;
    ss->mars.vy = 0;
    ss->mars.vz = 0;

    ss->jupiter.x = 7.780e11;
    ss->jupiter.y = 0;
    ss->jupiter.z = 0;
    ss->jupiter.vx = 0;
    ss->jupiter.vy = 0;
    ss->jupiter.vz = 0;
}

void advance_planets(solar_system_t *ss, double dt) {
    ss->earth.vx += ss->earth.vz * ss->earth.vy * dt;
    ss->earth.vy += ss->earth.vx * ss->earth.vz * dt;
    ss->earth.vz += ss->earth.vy * ss->earth.vx * dt;

    ss->mars.vx += ss->mars.vz * ss->mars.vy * dt;
    ss->mars.vy += ss->mars.vx * ss->mars.vz * dt;
    ss->mars.vz += ss->mars.vy * ss->mars.vx * dt;

    ss->jupiter.vx += ss->jupiter.vz * ss->jupiter.vy * dt;
    ss->jupiter.vy += ss->jupiter.vx * ss->jupiter.vz * dt;
    ss->jupiter.vz += ss->jupiter.vy * ss->jupiter.vx * dt;
}

void print_planets(solar_system_t *ss) {
    printf("Earth: (%f, %f, %f) (%f, %f, %f)\n", ss->earth.x, ss->earth.y, ss->earth.z, ss->earth.vx, ss->earth.vy, ss->earth.vz);
    printf("Mars: (%f, %f, %f) (%f, %f, %f)\n", ss->mars.x, ss->mars.y, ss->mars.z, ss->mars.vx, ss->mars.vy, ss->mars.vz);
    printf("Jupiter: (%f, %f, %f) (%f, %f, %f)\n", ss->jupiter.x, ss->jupiter.y, ss->jupiter.z, ss->jupiter.vx, ss->jupiter.vy, ss->jupiter.vz);
}

int main() {
    double dt = 1; // seconds
    int num_steps = 1000;
    solar_system_t ss;
    initialize_planets(&ss);

    for (int i = 0; i < num_steps; i++) {
        advance_planets(&ss, dt);
        print_planets(&ss);
        printf("\n");
    }

    return 0;
}