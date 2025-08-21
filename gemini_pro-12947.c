//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: innovative
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67408e-11 // Gravitational constant
#define DT 86400 // Time step (1 day)

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

Body sun = { // Sun
    .mass = 1.989e30,
    .x = 0,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 0,
    .vz = 0
};

Body earth = { // Earth
    .mass = 5.972e24,
    .x = 1.496e11,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 30000,
    .vz = 0
};

Body moon = { // Moon
    .mass = 7.348e22,
    .x = 3.844e8,
    .y = 0,
    .z = 0,
    .vx = 0,
    .vy = 1022,
    .vz = 0
};

int main() {
    int i, j;
    double dx, dy, dz, r, f;

    // Simulate for 100 years
    for (i = 0; i < 36500; i++) {
        // Calculate the force between each pair of bodies
        for (j = 0; j < 3; j++) {
            if (j == 0) { // Sun
                dx = earth.x - sun.x;
                dy = earth.y - sun.y;
                dz = earth.z - sun.z;
            } else if (j == 1) { // Earth
                dx = moon.x - earth.x;
                dy = moon.y - earth.y;
                dz = moon.z - earth.z;
            } else if (j == 2) { // Moon
                dx = sun.x - moon.x;
                dy = sun.y - moon.y;
                dz = sun.z - moon.z;
            }

            r = sqrt(dx * dx + dy * dy + dz * dz);
            f = G * sun.mass * earth.mass / (r * r);

            // Calculate the acceleration on each body
            if (j == 0) { // Sun
                earth.vx += f * dx / r;
                earth.vy += f * dy / r;
                earth.vz += f * dz / r;
            } else if (j == 1) { // Earth
                moon.vx += f * dx / r;
                moon.vy += f * dy / r;
                moon.vz += f * dz / r;
            } else if (j == 2) { // Moon
                sun.vx += f * dx / r;
                sun.vy += f * dy / r;
                sun.vz += f * dz / r;
            }
        }

        // Update the positions and velocities of each body
        sun.x += sun.vx * DT;
        sun.y += sun.vy * DT;
        sun.z += sun.vz * DT;

        earth.x += earth.vx * DT;
        earth.y += earth.vy * DT;
        earth.z += earth.vz * DT;

        moon.x += moon.vx * DT;
        moon.y += moon.vy * DT;
        moon.z += moon.vz * DT;

        // Print the positions of each body every year
        if (i % 365 == 0) {
            printf("Sun: (%.2lf, %.2lf, %.2lf)\n", sun.x, sun.y, sun.z);
            printf("Earth: (%.2lf, %.2lf, %.2lf)\n", earth.x, earth.y, earth.z);
            printf("Moon: (%.2lf, %.2lf, %.2lf)\n", moon.x, moon.y, moon.z);
            printf("\n");
        }
    }

    return 0;
}