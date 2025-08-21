//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // gravitational constant
#define PI 3.14159265359 // pi

// structure to represent a planet
typedef struct {
    double mass; // mass of the planet in kilograms
    double radius; // radius of the planet in meters
    double position[3]; // position of the planet in 3D space
    double velocity[3]; // velocity of the planet in 3D space
} Planet;

// function to calculate the force of gravity between two planets
double calculate_gravity(Planet p1, Planet p2) {
    double r = sqrt(pow(p1.position[0] - p2.position[0], 2) +
                    pow(p1.position[1] - p2.position[1], 2) +
                    pow(p1.position[2] - p2.position[2], 2));
    double force = G * p1.mass * p2.mass / r;
    return force;
}

// function to calculate the acceleration of a planet
double calculate_acceleration(Planet p1, Planet p2) {
    double force = calculate_gravity(p1, p2);
    double acceleration = force / p1.mass;
    return acceleration;
}

// function to update the position and velocity of a planet
void update_planet(Planet *p, double dt) {
    double acceleration = calculate_acceleration(*p, *p);
    double dx = p->velocity[0] * dt;
    double dy = p->velocity[1] * dt;
    double dz = p->velocity[2] * dt;
    p->position[0] += dx;
    p->position[1] += dy;
    p->position[2] += dz;
    p->velocity[0] += acceleration * dt;
    p->velocity[1] += acceleration * dt;
    p->velocity[2] += acceleration * dt;
}

// function to simulate the motion of a planet in a gravitational field
void simulate_planet(Planet *planet, double dt, int nsteps) {
    for (int i = 0; i < nsteps; i++) {
        update_planet(planet, dt);
    }
}

int main() {
    // initialize the planets
    Planet earth;
    earth.mass = 5.97237e24; // mass of Earth in kg
    earth.radius = 6.371e6; // radius of Earth in m
    earth.position[0] = 0; // initial position of Earth
    earth.position[1] = 0;
    earth.position[2] = 0;
    earth.velocity[0] = 0; // initial velocity of Earth
    earth.velocity[1] = 29.78;
    earth.velocity[2] = 0;

    Planet moon;
    moon.mass = 7.349e22; // mass of Moon in kg
    moon.radius = 1.738e6; // radius of Moon in m
    moon.position[0] = 384400; // initial position of Moon
    moon.position[1] = 0;
    moon.position[2] = 0;
    moon.velocity[0] = 3.02; // initial velocity of Moon
    moon.velocity[1] = 0;
    moon.velocity[2] = 0;

    // simulate the motion of the Earth and Moon for 1000 seconds
    simulate_planet(&earth, 1, 1000);
    simulate_planet(&moon, 1, 1000);

    // print the final positions and velocities of the Earth and Moon
    printf("Earth position: (%lf, %lf, %lf)\n", earth.position[0], earth.position[1], earth.position[2]);
    printf("Earth velocity: (%lf, %lf, %lf)\n", earth.velocity[0], earth.velocity[1], earth.velocity[2]);
    printf("Moon position: (%lf, %lf, %lf)\n", moon.position[0], moon.position[1], moon.position[2]);
    printf("Moon velocity: (%lf, %lf, %lf)\n", moon.velocity[0], moon.velocity[1], moon.velocity[2]);

    return 0;
}