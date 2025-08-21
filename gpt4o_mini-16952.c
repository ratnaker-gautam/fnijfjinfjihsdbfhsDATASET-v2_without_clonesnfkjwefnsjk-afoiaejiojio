//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_PLANETS 3
#define TIME_STEP 1.0 // seconds
#define SIMULATION_TIME 100.0 // seconds

typedef struct {
    char *name;
    double mass; // in kg
    double position[3]; // x, y, z coordinates
} Planet;

typedef struct {
    double mass; // in kg
    double position[3]; // x, y, z coordinates
    double velocity[3]; // x, y, z coordinates
} Object;

void initialize_planets(Planet planets[]) {
    planets[0].name = "Earth";
    planets[0].mass = 5.972e24;
    planets[0].position[0] = 1.496e11; // 1 AU in meters
    planets[0].position[1] = 0.0;
    planets[0].position[2] = 0.0;

    planets[1].name = "Mars";
    planets[1].mass = 6.4171e23;
    planets[1].position[0] = 2.279e11; // 1.52 AU in meters
    planets[1].position[1] = 0.0;
    planets[1].position[2] = 0.0;

    planets[2].name = "Jupiter";
    planets[2].mass = 1.898e27;
    planets[2].position[0] = 7.785e11; // 5.2 AU in meters
    planets[2].position[1] = 0.0;
    planets[2].position[2] = 0.0;
}

void initialize_object(Object *object) {
    object->mass = 1000.0; // mass in kg
    object->position[0] = 0.0; // start at origin
    object->position[1] = 0.0;
    object->position[2] = 0.0;

    object->velocity[0] = 0.0; // initial velocity
    object->velocity[1] = 0.0;
    object->velocity[2] = 0.0;
}

void compute_gravitational_force(Planet planets[], Object *object, double force[3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        double dx = planets[i].position[0] - object->position[0];
        double dy = planets[i].position[1] - object->position[1];
        double dz = planets[i].position[2] - object->position[2];
        double distance_squared = dx * dx + dy * dy + dz * dz;
        double distance = sqrt(distance_squared);

        if (distance > 0) {
            double f = (G * planets[i].mass * object->mass) / distance_squared;
            force[0] += f * (dx / distance);
            force[1] += f * (dy / distance);
            force[2] += f * (dz / distance);
        }
    }
}

void update_position(Object *object, double force[3]) {
    double acceleration[3];
    for (int i = 0; i < 3; i++) {
        acceleration[i] = force[i] / object->mass; // F = ma -> a = F/m
        object->velocity[i] += acceleration[i] * TIME_STEP; // update velocity
        object->position[i] += object->velocity[i] * TIME_STEP; // update position
    }
}

void run_simulation(Object *object, Planet planets[]) {
    double time = 0.0;
    while (time < SIMULATION_TIME) {
        double force[3] = {0.0, 0.0, 0.0};
        compute_gravitational_force(planets, object, force);
        update_position(object, force);

        printf("Time: %.2f s, Position: (%.2f, %.2f, %.2f), Velocity: (%.2f, %.2f, %.2f)\n",
               time, object->position[0], object->position[1], object->position[2], 
               object->velocity[0], object->velocity[1], object->velocity[2]);

        time += TIME_STEP;
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    Object object;
    initialize_object(&object);

    run_simulation(&object, planets);

    return 0;
}