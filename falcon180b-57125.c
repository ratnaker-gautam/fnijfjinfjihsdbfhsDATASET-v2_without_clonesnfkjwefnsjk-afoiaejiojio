//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define G 6.674e-11
#define DAY 86400000 // 1 day in milliseconds

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

void init_planet(Planet *planet, double x, double y, double z, double vx, double vy, double vz, double mass) {
    planet->x = x;
    planet->y = y;
    planet->z = z;
    planet->vx = vx;
    planet->vy = vy;
    planet->vz = vz;
    planet->ax = 0;
    planet->ay = 0;
    planet->az = 0;
    planet->mass = mass;
}

void update_acceleration(Planet *planet) {
    double dx = planet->x - 0; // center of the planet
    double dy = planet->y - 0;
    double dz = planet->z - 0;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    planet->ax = -G * planet->mass * dx / (r*r*r);
    planet->ay = -G * planet->mass * dy / (r*r*r);
    planet->az = -G * planet->mass * dz / (r*r*r);
}

void update_velocity(Planet *planet, double dt) {
    planet->vx += planet->ax * dt;
    planet->vy += planet->ay * dt;
    planet->vz += planet->az * dt;
}

void update_position(Planet *planet, double dt) {
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
    planet->z += planet->vz * dt;
}

int main() {
    srand(time(NULL));

    // Initialize planets
    Planet earth, moon;
    init_planet(&earth, 0, 0, 0, 0, 0, 0, 5.97e24);
    init_planet(&moon, 384400, 0, 0, 0, 0, 0, 7.35e22);

    // Simulation loop
    double dt = DAY / 1000; // 1 day in seconds
    while (1) {
        update_acceleration(&earth);
        update_acceleration(&moon);
        update_velocity(&earth, dt);
        update_velocity(&moon, dt);
        update_position(&earth, dt);
        update_position(&moon, dt);

        // Check for collision
        double dx = earth.x - moon.x;
        double dy = earth.y - moon.y;
        double dz = earth.z - moon.z;
        double r = sqrt(dx*dx + dy*dy + dz*dz);
        if (r < (earth.mass + moon.mass) / (3.0*G)) {
            printf("Collision detected!\n");
            break;
        }

        printf("Time: %f seconds\n", earth.x / (2 * PI * 6378137)); // Convert distance to time
    }

    return 0;
}