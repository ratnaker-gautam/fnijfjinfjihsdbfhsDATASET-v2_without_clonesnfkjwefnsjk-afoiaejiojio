//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11

typedef struct Planet {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

int main() {
    Planet planets[] = {
        {"Sun", 1.989e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Earth", 5.972e24, 1.518e11, 0.0, 0.0, 0.0, 0.0, 0.0},
        {"Mars", 0.643e24, 2.48e11, 0.0, 0.0, 0.0, 0.0, 0.0}
    };

    double dt = 0.01;
    double t = 0.0;

    while (t < 60.0) {
        for (int i = 0; i < 3; i++) {
            for (int j = i; j < 3; j++) {
                if (i != j) {
                    double dx = planets[i].x - planets[j].x;
                    double dy = planets[i].y - planets[j].y;
                    double dz = planets[i].z - planets[j].z;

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

    for (int i = 0; i < 3; i++) {
        printf("%s: x = %.2lf, y = %.2lf, z = %.2lf\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}