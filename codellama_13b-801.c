//Code Llama-13B DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
// Unique C Physics Simulation Example Program
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265359
#define G 6.67408e-11
#define EARTH_MASS 5.97237e24
#define EARTH_RADIUS 6.371e6

typedef struct {
    double x;
    double y;
    double z;
} Vector3;

typedef struct {
    double mass;
    double radius;
    Vector3 pos;
    Vector3 vel;
} Planet;

Planet planets[10];
int num_planets = 10;

void init_planets() {
    for (int i = 0; i < num_planets; i++) {
        planets[i].mass = EARTH_MASS;
        planets[i].radius = EARTH_RADIUS;
        planets[i].pos.x = 0.0;
        planets[i].pos.y = 0.0;
        planets[i].pos.z = 0.0;
        planets[i].vel.x = 0.0;
        planets[i].vel.y = 0.0;
        planets[i].vel.z = 0.0;
    }
}

void simulate_planets() {
    double time_step = 0.01;
    for (int i = 0; i < num_planets; i++) {
        Vector3 accel = {0.0, 0.0, 0.0};
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                double dx = planets[j].pos.x - planets[i].pos.x;
                double dy = planets[j].pos.y - planets[i].pos.y;
                double dz = planets[j].pos.z - planets[i].pos.z;
                double dist = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * planets[j].mass / dist;
                accel.x += force * dx / dist;
                accel.y += force * dy / dist;
                accel.z += force * dz / dist;
            }
        }
        planets[i].vel.x += accel.x * time_step;
        planets[i].vel.y += accel.y * time_step;
        planets[i].vel.z += accel.z * time_step;
        planets[i].pos.x += planets[i].vel.x * time_step;
        planets[i].pos.y += planets[i].vel.y * time_step;
        planets[i].pos.z += planets[i].vel.z * time_step;
    }
}

void print_planets() {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d:\n", i);
        printf("  Position: (%lf, %lf, %lf)\n", planets[i].pos.x, planets[i].pos.y, planets[i].pos.z);
        printf("  Velocity: (%lf, %lf, %lf)\n", planets[i].vel.x, planets[i].vel.y, planets[i].vel.z);
    }
}

int main() {
    srand(time(NULL));
    init_planets();
    simulate_planets();
    print_planets();
    return 0;
}