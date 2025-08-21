//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.67408e-11

typedef struct {
    double x, y, z;
} vector3_t;

typedef struct {
    vector3_t pos, vel, acc;
    double mass;
} planet_t;

void compute_force(planet_t *planet, planet_t *other_planet) {
    double distance, force, direction;

    distance = sqrt((planet->pos.x - other_planet->pos.x) * (planet->pos.x - other_planet->pos.x) + (planet->pos.y - other_planet->pos.y) * (planet->pos.y - other_planet->pos.y) + (planet->pos.z - other_planet->pos.z) * (planet->pos.z - other_planet->pos.z));
    force = G * planet->mass * other_planet->mass / distance;
    direction = atan2(other_planet->pos.y - planet->pos.y, other_planet->pos.x - planet->pos.x);

    planet->acc.x += force * cos(direction);
    planet->acc.y += force * sin(direction);
    planet->acc.z += force * 0;
}

void update_velocity(planet_t *planet, double time_step) {
    planet->vel.x += planet->acc.x * time_step;
    planet->vel.y += planet->acc.y * time_step;
    planet->vel.z += planet->acc.z * time_step;
}

void update_position(planet_t *planet, double time_step) {
    planet->pos.x += planet->vel.x * time_step;
    planet->pos.y += planet->vel.y * time_step;
    planet->pos.z += planet->vel.z * time_step;
}

void print_planet(planet_t planet) {
    printf("Planet at (%.2f, %.2f, %.2f) with velocity (%.2f, %.2f, %.2f) and acceleration (%.2f, %.2f, %.2f)\n", planet.pos.x, planet.pos.y, planet.pos.z, planet.vel.x, planet.vel.y, planet.vel.z, planet.acc.x, planet.acc.y, planet.acc.z);
}

int main() {
    planet_t planets[3];

    planets[0].pos.x = 1.0;
    planets[0].pos.y = 0.0;
    planets[0].pos.z = 0.0;
    planets[0].vel.x = 0.0;
    planets[0].vel.y = 0.0;
    planets[0].vel.z = 0.0;
    planets[0].acc.x = 0.0;
    planets[0].acc.y = 0.0;
    planets[0].acc.z = 0.0;
    planets[0].mass = 1.0;

    planets[1].pos.x = 2.0;
    planets[1].pos.y = 0.0;
    planets[1].pos.z = 0.0;
    planets[1].vel.x = 0.0;
    planets[1].vel.y = 0.0;
    planets[1].vel.z = 0.0;
    planets[1].acc.x = 0.0;
    planets[1].acc.y = 0.0;
    planets[1].acc.z = 0.0;
    planets[1].mass = 2.0;

    planets[2].pos.x = 3.0;
    planets[2].pos.y = 0.0;
    planets[2].pos.z = 0.0;
    planets[2].vel.x = 0.0;
    planets[2].vel.y = 0.0;
    planets[2].vel.z = 0.0;
    planets[2].acc.x = 0.0;
    planets[2].acc.y = 0.0;
    planets[2].acc.z = 0.0;
    planets[2].mass = 3.0;

    for (int i = 0; i < 10000; i++) {
        for (int j = 0; j < 3; j++) {
            compute_force(&planets[j], &planets[(j+1) % 3]);
            update_velocity(&planets[j], 0.01);
            update_position(&planets[j], 0.01);
        }
    }

    for (int i = 0; i < 3; i++) {
        print_planet(planets[i]);
    }

    return 0;
}