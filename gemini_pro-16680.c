//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant
#define MASS_EARTH 5.972e24 // Earth's mass in kg
#define RADIUS_EARTH 6.371e6 // Earth's radius in m
#define DT 3600 // Timestep in seconds

typedef struct {
    double mass; // Mass in kg
    double x, y, z; // Position in m
    double vx, vy, vz; // Velocity in m/s
} Particle;

Particle sun = {
    .mass = 1.989e30, // Sun's mass in kg
    .x = 0,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 0,
    .vz = 0
};

Particle earth = {
    .mass = MASS_EARTH,
    .x = RADIUS_EARTH,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 29780, // Earth's orbital speed in m/s
    .vz = 0
};

int main() {
    double force_x, force_y, force_z;
    double distance_x, distance_y, distance_z;
    double distance;
    double r2;
    int i;

    // Simulate the motion of the Earth around the Sun for 1 year
    for (i = 0; i < 365 * 24 * 60 * 60 / DT; i++) {
        // Calculate the force between the Sun and the Earth
        distance_x = sun.x - earth.x;
        distance_y = sun.y - earth.y;
        distance_z = sun.z - earth.z;

        distance = sqrt(distance_x * distance_x + distance_y * distance_y + distance_z * distance_z);
        r2 = distance * distance;

        force_x = G * sun.mass * earth.mass * distance_x / r2;
        force_y = G * sun.mass * earth.mass * distance_y / r2;
        force_z = G * sun.mass * earth.mass * distance_z / r2;

        // Update the velocity of the Earth
        earth.vx += force_x / earth.mass * DT;
        earth.vy += force_y / earth.mass * DT;
        earth.vz += force_z / earth.mass * DT;

        // Update the position of the Earth
        earth.x += earth.vx * DT;
        earth.y += earth.vy * DT;
        earth.z += earth.vz * DT;

        // Print the position of the Earth
        printf("%.2f %.2f %.2f\n", earth.x / RADIUS_EARTH, earth.y / RADIUS_EARTH, earth.z / RADIUS_EARTH);
    }

    return 0;
}