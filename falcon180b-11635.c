//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the planet parameters
#define PLANET_MASS 6.0e24
#define PLANET_RADIUS 6378.0
#define GRAVITY_CONSTANT 6.674e-11

// Define the simulation parameters
#define TIME_STEP 0.01
#define SIMULATION_TIME 1000.0

struct Vector3D {
    double x;
    double y;
    double z;
};

struct Planet {
    struct Vector3D position;
    struct Vector3D velocity;
    double mass;
};

void calculate_acceleration(struct Planet *planet, double dt) {
    struct Vector3D acceleration;
    acceleration.x = 0.0;
    acceleration.y = 0.0;
    acceleration.z = -GRAVITY_CONSTANT * planet->mass / pow(planet->position.x, 2.0) - GRAVITY_CONSTANT * planet->mass / pow(planet->position.y, 2.0) - GRAVITY_CONSTANT * planet->mass / pow(planet->position.z, 2.0);
    planet->velocity.x += acceleration.x * dt;
    planet->velocity.y += acceleration.y * dt;
    planet->velocity.z += acceleration.z * dt;
}

void calculate_position(struct Planet *planet, double dt) {
    planet->position.x += planet->velocity.x * dt;
    planet->position.y += planet->velocity.y * dt;
    planet->position.z += planet->velocity.z * dt;
}

int main() {
    srand(time(NULL));

    // Initialize the planet
    struct Planet earth;
    earth.position.x = 0.0;
    earth.position.y = 0.0;
    earth.position.z = 0.0;
    earth.velocity.x = 0.0;
    earth.velocity.y = 0.0;
    earth.velocity.z = 0.0;
    earth.mass = PLANET_MASS;

    // Simulate the gravity
    double dt = TIME_STEP;
    double t = 0.0;
    while (t < SIMULATION_TIME) {
        calculate_acceleration(&earth, dt);
        calculate_position(&earth, dt);
        t += dt;
    }

    // Print the results
    printf("Simulation completed!\n");
    printf("Time elapsed: %f seconds\n", t);
    printf("Final position: (%f, %f, %f)\n", earth.position.x, earth.position.y, earth.position.z);

    return 0;
}