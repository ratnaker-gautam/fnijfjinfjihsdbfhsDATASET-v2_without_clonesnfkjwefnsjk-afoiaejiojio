//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct { double x, y, z; } Vector3D;
typedef struct { double m; Vector3D r, v; } Body;

const double G = 6.67408e-11; // Gravitational constant (N m^2/kg^2)
const double dt = 1e3; // Time step (s)

int main() {
    // Initialize bodies
    int nbodies = 8;
    Body bodies[] = {
        // Sun
        { 1.989e30, { 0, 0, 0 }, { 0, 0, 0 } },
        // Mercury
        { 3.302e23, { 0, 5.79e10, 0 }, { 47400, 0, 0 } },
        // Venus
        { 4.867e24, { 0, 1.082e11, 0 }, { 35020, 0, 0 } },
        // Earth
        { 5.972e24, { 0, 1.496e11, 0 }, { 29780, 0, 0 } },
        // Mars
        { 6.417e23, { 0, 2.279e11, 0 }, { 24070, 0, 0 } },
        // Jupiter
        { 1.899e27, { 0, 7.785e11, 0 }, { 13070, 0, 0 } },
        // Saturn
        { 5.685e26, { 0, 1.433e12, 0 }, { 9680, 0, 0 } },
        // Uranus
        { 8.683e25, { 0, 2.872e12, 0 }, { 6800, 0, 0 } },
    };

    // Simulation loop
    for (int i = 0; i < 10000; i++) {
        // Calculate gravitational forces
        for (int j = 0; j < nbodies; j++) {
            for (int k = j + 1; k < nbodies; k++) {
                // Calculate distance vector
                Vector3D r = {
                    bodies[k].r.x - bodies[j].r.x,
                    bodies[k].r.y - bodies[j].r.y,
                    bodies[k].r.z - bodies[j].r.z
                };
                double r_mag = sqrt(pow(r.x, 2) + pow(r.y, 2) + pow(r.z, 2));

                // Calculate gravitational force
                Vector3D f = {
                    G * bodies[j].m * bodies[k].m * r.x / pow(r_mag, 3),
                    G * bodies[j].m * bodies[k].m * r.y / pow(r_mag, 3),
                    G * bodies[j].m * bodies[k].m * r.z / pow(r_mag, 3)
                };

                // Apply force to bodies
                bodies[j].v.x += f.x * dt / bodies[j].m;
                bodies[j].v.y += f.y * dt / bodies[j].m;
                bodies[j].v.z += f.z * dt / bodies[j].m;

                bodies[k].v.x -= f.x * dt / bodies[k].m;
                bodies[k].v.y -= f.y * dt / bodies[k].m;
                bodies[k].v.z -= f.z * dt / bodies[k].m;
            }
        }

        // Update positions and velocities
        for (int j = 0; j < nbodies; j++) {
            bodies[j].r.x += bodies[j].v.x * dt;
            bodies[j].r.y += bodies[j].v.y * dt;
            bodies[j].r.z += bodies[j].v.z * dt;
        }
    }

    // Print results
    for (int j = 0; j < nbodies; j++) {
        printf("Body %d: (%.2f, %.2f, %.2f)\n", j + 1, bodies[j].r.x, bodies[j].r.y, bodies[j].r.z);
    }

    return 0;
}