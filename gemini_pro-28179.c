//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Planet struct
typedef struct {
    double mass; // Mass in kg
    double radius; // Radius in m
    double x, y, z; // Position in m
    double vx, vy, vz; // Velocity in m/s
} Planet;

// Function to calculate the gravitational force between two planets
void calculateForce(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;

    double r = sqrt(dx * dx + dy * dy + dz * dz);

    double f = G * p1->mass * p2->mass / (r * r);

    p1->vx += f * dx / r;
    p1->vy += f * dy / r;
    p1->vz += f * dz / r;

    p2->vx -= f * dx / r;
    p2->vy -= f * dy / r;
    p2->vz -= f * dz / r;
}

// Function to update the position and velocity of a planet
void updatePlanet(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

// Main function
int main() {
    // Initialize the planets
    Planet sun = {1.989e30, 6.963e8, 0, 0, 0, 0, 0, 0};
    Planet mercury = {3.302e23, 2.44e6, 5.79e10, 0, 0, 0, 0, 47400};
    Planet venus = {4.867e24, 6.052e6, 1.082e11, 0, 0, 0, 0, 35020};
    Planet earth = {5.972e24, 6.371e6, 1.496e11, 0, 0, 0, 0, 29780};
    Planet mars = {6.417e23, 3.396e6, 2.279e11, 0, 0, 0, 0, 24070};
    Planet jupiter = {1.898e27, 7.149e7, 7.785e11, 0, 0, 0, 0, 13070};
    Planet saturn = {5.684e26, 6.027e7, 1.433e12, 0, 0, 0, 0, 9690};
    Planet uranus = {8.683e25, 2.556e7, 2.872e12, 0, 0, 0, 0, 6800};
    Planet neptune = {1.024e26, 2.476e7, 4.504e12, 0, 0, 0, 0, 5430};

    // Initialize the time step
    double dt = 86400; // 1 day

    // Run the simulation for 100 years
    for (int i = 0; i < 100 * 365; i++) {
        // Calculate the force between each pair of planets
        calculateForce(&sun, &mercury);
        calculateForce(&sun, &venus);
        calculateForce(&sun, &earth);
        calculateForce(&sun, &mars);
        calculateForce(&sun, &jupiter);
        calculateForce(&sun, &saturn);
        calculateForce(&sun, &uranus);
        calculateForce(&sun, &neptune);

        calculateForce(&mercury, &venus);
        calculateForce(&mercury, &earth);
        calculateForce(&mercury, &mars);
        calculateForce(&mercury, &jupiter);
        calculateForce(&mercury, &saturn);
        calculateForce(&mercury, &uranus);
        calculateForce(&mercury, &neptune);

        calculateForce(&venus, &earth);
        calculateForce(&venus, &mars);
        calculateForce(&venus, &jupiter);
        calculateForce(&venus, &saturn);
        calculateForce(&venus, &uranus);
        calculateForce(&venus, &neptune);

        calculateForce(&earth, &mars);
        calculateForce(&earth, &jupiter);
        calculateForce(&earth, &saturn);
        calculateForce(&earth, &uranus);
        calculateForce(&earth, &neptune);

        calculateForce(&mars, &jupiter);
        calculateForce(&mars, &saturn);
        calculateForce(&mars, &uranus);
        calculateForce(&mars, &neptune);

        calculateForce(&jupiter, &saturn);
        calculateForce(&jupiter, &uranus);
        calculateForce(&jupiter, &neptune);

        calculateForce(&saturn, &uranus);
        calculateForce(&saturn, &neptune);

        calculateForce(&uranus, &neptune);

        // Update the position and velocity of each planet
        updatePlanet(&sun, dt);
        updatePlanet(&mercury, dt);
        updatePlanet(&venus, dt);
        updatePlanet(&earth, dt);
        updatePlanet(&mars, dt);
        updatePlanet(&jupiter, dt);
        updatePlanet(&saturn, dt);
        updatePlanet(&uranus, dt);
        updatePlanet(&neptune, dt);
    }

    // Print the final positions of the planets
    printf("Sun: %.2f, %.2f, %.2f\n", sun.x, sun.y, sun.z);
    printf("Mercury: %.2f, %.2f, %.2f\n", mercury.x, mercury.y, mercury.z);
    printf("Venus: %.2f, %.2f, %.2f\n", venus.x, venus.y, venus.z);
    printf("Earth: %.2f, %.2f, %.2f\n", earth.x, earth.y, earth.z);
    printf("Mars: %.2f, %.2f, %.2f\n", mars.x, mars.y, mars.z);
    printf("Jupiter: %.2f, %.2f, %.2f\n", jupiter.x, jupiter.y, jupiter.z);
    printf("Saturn: %.2f, %.2f, %.2f\n", saturn.x, saturn.y, saturn.z);
    printf("Uranus: %.2f, %.2f, %.2f\n", uranus.x, uranus.y, uranus.z);
    printf("Neptune: %.2f, %.2f, %.2f\n", neptune.x, neptune.y, neptune.z);

    return 0;
}