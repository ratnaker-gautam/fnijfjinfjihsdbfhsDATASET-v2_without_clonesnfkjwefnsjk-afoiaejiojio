//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: complex
#include <stdio.h>
#include <math.h>

// Structure for the celestial bodies
typedef struct {
    double mass;
    double position[3];
    double velocity[3];
} CelestialBody;

// Function to calculate the gravitational force between two celestial bodies
double calculateGravitationalForce(CelestialBody* body1, CelestialBody* body2) {
    double distance = sqrt(pow(body1->position[0] - body2->position[0], 2) + pow(body1->position[1] - body2->position[1], 2) + pow(body1->position[2] - body2->position[2], 2));
    double force = 6.674 * pow(distance, -1);
    return force;
}

// Function to update the velocity of a celestial body due to gravitational force
void updateVelocity(CelestialBody* body, double force) {
    double acceleration = force / body->mass;
    body->velocity[0] += acceleration * body->position[0];
    body->velocity[1] += acceleration * body->position[1];
    body->velocity[2] += acceleration * body->position[2];
}

int main() {
    // Define celestial bodies
    CelestialBody earth;
    earth.mass = 5.972;
    earth.position[0] = 0;
    earth.position[1] = 0;
    earth.position[2] = 0;
    earth.velocity[0] = 0;
    earth.velocity[1] = 0;
    earth.velocity[2] = 0;

    CelestialBody moon;
    moon.mass = 0.01;
    moon.position[0] = 1;
    moon.position[1] = 0;
    moon.position[2] = 0;
    moon.velocity[0] = 0.01;
    moon.velocity[1] = 0;
    moon.velocity[2] = 0;

    // Calculate gravitational force
    double force = calculateGravitationalForce(&earth, &moon);

    // Update velocity of moon due to gravitational force
    updateVelocity(&moon, force);

    printf("Gravitational force between Earth and Moon: %.2f\n", force);
    printf("Updated velocity of Moon: (%d, %d, %d)\n", moon.velocity[0], moon.velocity[1], moon.velocity[2]);

    return 0;
}