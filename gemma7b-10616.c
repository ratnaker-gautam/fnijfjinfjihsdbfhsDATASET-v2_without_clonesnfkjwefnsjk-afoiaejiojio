//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: real-life
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct Planet {
    char name[20];
    double mass, x, y, z, vx, vy, vz;
} Planet;

int main() {

    Planet planets[] = {
        {"Sun", 1.98e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Earth", 5.97e24, 1.51e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.64e24, 2.28e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Jupiter", 5.90e24, 5.20e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Saturn", 5.30e24, 9.54e11, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    double t = 0.0;
    double dt = 0.01;

    while (t < 60.0) {
        for (int i = 0; i < 5; i++) {
            for (int j = i; j < 5; j++) {
                if (i != j) {
                    double dx = planets[j].x - planets[i].x;
                    double dy = planets[j].y - planets[i].y;
                    double dz = planets[j].z - planets[i].z;

                    double distance = sqrt(dx * dx + dy * dy + dz * dz);

                    double force = G * planets[i].mass * planets[j].mass / distance * distance;

                    double ax = force * dx / planets[i].mass;
                    double ay = force * dy / planets[i].mass;
                    double az = force * dz / planets[i].mass;

                    planets[i].vx += ax * dt;
                    planets[i].vy += ay * dt;
                    planets[i].vz += az * dt;
                }
            }
        }

        t += dt;
    }

    for (int i = 0; i < 5; i++) {
        printf("%s: x = %.2lf, y = %.2lf, z = %.2lf\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}