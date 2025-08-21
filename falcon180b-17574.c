//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational Constant
#define DAY 86400 // Seconds in a day

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double mass;
    Vector position;
    Vector velocity;
} Planet;

Planet planets[] = {
    {6.42e23, {0, 0, 0}, {0, 0, 0}}, // Sun
    {5.97e24, {1.496e11, 0, 0}, {0, 0, 0}}, // Earth
    {8.68e23, {2.279e11, 0, 0}, {0, 0, 0}}, // Jupiter
};

int main() {
    int i, j;
    double dt = DAY / 1000.0; // Time step in seconds

    for (i = 0; i < 100; i++) {
        for (j = 0; j < sizeof(planets) / sizeof(Planet); j++) {
            Vector force = {0, 0, 0};
            Vector r = {planets[j].position.x - planets[0].position.x, planets[j].position.y - planets[0].position.y, planets[j].position.z - planets[0].position.z};
            double r_mag = sqrt(r.x * r.x + r.y * r.y + r.z * r.z);

            if (j > 0) {
                force.x = G * planets[j].mass * planets[0].mass / pow(r_mag, 3) * r.x;
                force.y = G * planets[j].mass * planets[0].mass / pow(r_mag, 3) * r.y;
                force.z = G * planets[j].mass * planets[0].mass / pow(r_mag, 3) * r.z;
            }

            planets[j].velocity.x += force.x * dt;
            planets[j].velocity.y += force.y * dt;
            planets[j].velocity.z += force.z * dt;

            planets[j].position.x += planets[j].velocity.x * dt;
            planets[j].position.y += planets[j].velocity.y * dt;
            planets[j].position.z += planets[j].velocity.z * dt;
        }
    }

    return 0;
}