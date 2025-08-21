//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
} Vector;

typedef struct {
    double mass;
    Vector position, velocity;
} Body;

Body bodies[] = {
    {1.989e30, {0, 0, 0}, {0, 0, 0}}, // Sun
    {5.972e24, {-1.496e11, 0, 0}, {0, 29.78e3, 0}}, // Mercury
    {7.348e22, {-1.082e11, 0, 0}, {0, 35.02e3, 0}}, // Venus
    {5.9736e24, {-5.674e10, 0, 0}, {0, 29.79e3, 0}}, // Earth
    {8.6832e25, {7.23e10, 0, 0}, {0, 24.08e3, 0}}, // Mars
    {1.899e27, {2.792e12, 0, 0}, {0, 13.07e3, 0}}, // Jupiter
    {5.685e26, {6.204e12, 0, 0}, {0, 9.69e3, 0}}, // Saturn
    {8.68e25, {1.280e12, 0, 0}, {0, 6.81e3, 0}}, // Uranus
    {1.024e26, {2.735e12, 0, 0}, {0, 5.43e3, 0}}  // Neptune
};

const int n_bodies = sizeof(bodies) / sizeof(Body);

double G = 6.674e-11; // Gravitational constant

void calculate_forces() {
    for (int i = 0; i < n_bodies; i++) {
        for (int j = i + 1; j < n_bodies; j++) {
            Vector r = {bodies[j].position.x - bodies[i].position.x,
                        bodies[j].position.y - bodies[i].position.y,
                        bodies[j].position.z - bodies[i].position.z};
            double r_mag = sqrt(r.x * r.x + r.y * r.y + r.z * r.z);
            double force = G * bodies[i].mass * bodies[j].mass / (r_mag * r_mag);
            Vector f = {force * r.x / r_mag,
                        force * r.y / r_mag,
                        force * r.z / r_mag};
            bodies[i].velocity.x += f.x / bodies[i].mass;
            bodies[i].velocity.y += f.y / bodies[i].mass;
            bodies[i].velocity.z += f.z / bodies[i].mass;
            bodies[j].velocity.x -= f.x / bodies[j].mass;
            bodies[j].velocity.y -= f.y / bodies[j].mass;
            bodies[j].velocity.z -= f.z / bodies[j].mass;
        }
    }
}

void update_positions() {
    for (int i = 0; i < n_bodies; i++) {
        double dt = 86400; // One day
        bodies[i].position.x += bodies[i].velocity.x * dt;
        bodies[i].position.y += bodies[i].velocity.y * dt;
        bodies[i].position.z += bodies[i].velocity.z * dt;
    }
}

int main() {
    int t = 0;
    while (t < 365 * 100) {
        calculate_forces();
        update_positions();
        t++;
    }
    for (int i = 0; i < n_bodies; i++) {
        printf("%s: x = %f, y = %f, z = %f\n",
                i == 0 ? "Sun" : "Planet",
                bodies[i].position.x, bodies[i].position.y, bodies[i].position.z);
    }
    return 0;
}