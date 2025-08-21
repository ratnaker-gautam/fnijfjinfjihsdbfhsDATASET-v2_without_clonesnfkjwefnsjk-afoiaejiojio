//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67408e-11
#define PI 3.14159

struct planet {
    double mass;
    double radius;
    double position[3];
    double velocity[3];
};

void simulate_gravity(struct planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dist = sqrt(pow(planets[i].position[0] - planets[j].position[0], 2) + pow(planets[i].position[1] - planets[j].position[1], 2) + pow(planets[i].position[2] - planets[j].position[2], 2));
            double force = G * planets[i].mass * planets[j].mass / dist;
            double acceleration[3] = {0};
            acceleration[0] = force * (planets[j].position[0] - planets[i].position[0]) / dist;
            acceleration[1] = force * (planets[j].position[1] - planets[i].position[1]) / dist;
            acceleration[2] = force * (planets[j].position[2] - planets[i].position[2]) / dist;
            planets[i].velocity[0] += acceleration[0] * dt;
            planets[i].velocity[1] += acceleration[1] * dt;
            planets[i].velocity[2] += acceleration[2] * dt;
            planets[j].velocity[0] -= acceleration[0] * dt;
            planets[j].velocity[1] -= acceleration[1] * dt;
            planets[j].velocity[2] -= acceleration[2] * dt;
        }
    }
}

void update_position(struct planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].position[0] += planets[i].velocity[0] * dt;
        planets[i].position[1] += planets[i].velocity[1] * dt;
        planets[i].position[2] += planets[i].velocity[2] * dt;
    }
}

void print_planets(struct planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: mass = %f, radius = %f, position = (%f, %f, %f), velocity = (%f, %f, %f)\n", i, planets[i].mass, planets[i].radius, planets[i].position[0], planets[i].position[1], planets[i].position[2], planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}

int main() {
    int num_planets = 3;
    struct planet planets[num_planets];
    planets[0].mass = 1.0;
    planets[0].radius = 1.0;
    planets[0].position[0] = 1.0;
    planets[0].position[1] = 0.0;
    planets[0].position[2] = 0.0;
    planets[0].velocity[0] = 0.0;
    planets[0].velocity[1] = 0.0;
    planets[0].velocity[2] = 0.0;
    planets[1].mass = 1.0;
    planets[1].radius = 1.0;
    planets[1].position[0] = 0.0;
    planets[1].position[1] = 1.0;
    planets[1].position[2] = 0.0;
    planets[1].velocity[0] = 0.0;
    planets[1].velocity[1] = 0.0;
    planets[1].velocity[2] = 0.0;
    planets[2].mass = 1.0;
    planets[2].radius = 1.0;
    planets[2].position[0] = 0.0;
    planets[2].position[1] = 0.0;
    planets[2].position[2] = 1.0;
    planets[2].velocity[0] = 0.0;
    planets[2].velocity[1] = 0.0;
    planets[2].velocity[2] = 0.0;
    double dt = 0.01;
    int num_steps = 1000;
    for (int i = 0; i < num_steps; i++) {
        simulate_gravity(planets, num_planets, dt);
        update_position(planets, num_planets, dt);
    }
    print_planets(planets, num_planets);
    return 0;
}