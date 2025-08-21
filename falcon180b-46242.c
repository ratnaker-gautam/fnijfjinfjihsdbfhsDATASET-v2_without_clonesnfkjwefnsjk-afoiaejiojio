//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 0.01
#define PLANET_RADIUS 100
#define PLANET_MASS 1000
#define TIME_STEP 0.01

typedef struct {
    float x, y, z;
    float vx, vy, vz;
    float ax, ay, az;
    float mass;
} Planet;

void init_planet(Planet *planet, float x, float y, float z, float vx, float vy, float vz, float mass) {
    planet->x = x;
    planet->y = y;
    planet->z = z;
    planet->vx = vx;
    planet->vy = vy;
    planet->vz = vz;
    planet->mass = mass;
}

void apply_gravity(Planet *a, Planet *b) {
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float dz = b->z - a->z;
    float r = sqrt(dx * dx + dy * dy + dz * dz);
    float f = GRAVITY * (a->mass * b->mass) / (r * r);
    a->ax -= dx * f;
    a->ay -= dy * f;
    a->az -= dz * f;
    b->ax += dx * f;
    b->ay += dy * f;
    b->az += dz * f;
}

void update_velocity(Planet *planet, float dt) {
    planet->vx += planet->ax * dt;
    planet->vy += planet->ay * dt;
    planet->vz += planet->az * dt;
}

void update_position(Planet *planet, float dt) {
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
    planet->z += planet->vz * dt;
}

int main() {
    srand(time(NULL));

    Planet planet1, planet2;
    init_planet(&planet1, 0, 0, 0, 0, 0, 0, PLANET_MASS);
    init_planet(&planet2, 100, 0, 0, 0, 0, 0, PLANET_MASS);

    while (1) {
        apply_gravity(&planet1, &planet2);
        update_velocity(&planet1, TIME_STEP);
        update_velocity(&planet2, TIME_STEP);
        update_position(&planet1, TIME_STEP);
        update_position(&planet2, TIME_STEP);

        printf("Planet 1: (%f, %f, %f)\n", planet1.x, planet1.y, planet1.z);
        printf("Planet 2: (%f, %f, %f)\n", planet2.x, planet2.y, planet2.z);
        printf("\n");

        if (sqrt(pow(planet1.x - planet2.x, 2) + pow(planet1.y - planet2.y, 2) + pow(planet1.z - planet2.z, 2)) < PLANET_RADIUS) {
            printf("Collision detected!\n");
            break;
        }
    }

    return 0;
}