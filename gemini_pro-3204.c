//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

void init_sun(Planet *sun) {
    sun->mass = 1.989e30;
    sun->x = 0;
    sun->y = 0;
    sun->vx = 0;
    sun->vy = 0;
}

void init_earth(Planet *earth) {
    earth->mass = 5.972e24;
    earth->x = 1.5e11;
    earth->y = 0;
    earth->vx = 0;
    earth->vy = 30000;
}

void init_mars(Planet *mars) {
    mars->mass = 6.42e23;
    mars->x = 2.28e11;
    mars->y = 0;
    mars->vx = 0;
    mars->vy = 24000;
}

void calculate_force(Planet *sun, Planet *earth, Planet *mars) {
    // Calculate the force between the sun and the earth
    double dx = earth->x - sun->x;
    double dy = earth->y - sun->y;
    double r = sqrt(dx * dx + dy * dy);
    double f = G * sun->mass * earth->mass / (r * r);
    earth->vx += f * dx / r;
    earth->vy += f * dy / r;

    // Calculate the force between the sun and mars
    dx = mars->x - sun->x;
    dy = mars->y - sun->y;
    r = sqrt(dx * dx + dy * dy);
    f = G * sun->mass * mars->mass / (r * r);
    mars->vx += f * dx / r;
    mars->vy += f * dy / r;

    // Calculate the force between the earth and mars
    dx = mars->x - earth->x;
    dy = mars->y - earth->y;
    r = sqrt(dx * dx + dy * dy);
    f = G * earth->mass * mars->mass / (r * r);
    earth->vx -= f * dx / r;
    earth->vy -= f * dy / r;
    mars->vx += f * dx / r;
    mars->vy += f * dy / r;
}

void update_positions(Planet *earth, Planet *mars, double dt) {
    // Update the positions of the earth and mars
    earth->x += earth->vx * dt;
    earth->y += earth->vy * dt;
    mars->x += mars->vx * dt;
    mars->y += mars->vy * dt;
}

int main() {
    // Initialize the planets
    Planet sun;
    Planet earth;
    Planet mars;
    init_sun(&sun);
    init_earth(&earth);
    init_mars(&mars);

    // Set the time step
    double dt = 1000;

    // Run the simulation for 100000 time steps
    for (int i = 0; i < 100000; i++) {
        // Calculate the force between the planets
        calculate_force(&sun, &earth, &mars);

        // Update the positions of the planets
        update_positions(&earth, &mars, dt);

        // Print the positions of the planets
        printf("Earth: (%f, %f)\n", earth.x, earth.y);
        printf("Mars: (%f, %f)\n", mars.x, mars.y);
    }

    return 0;
}