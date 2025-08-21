//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: future-proof
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant in m^3 kg^-1 s^-2
#define PI 3.14159265
#define MAX_BODIES 100

typedef struct {
    double mass;       // mass of the celestial body (in kg)
    double position[2]; // x and y coordinates (in meters)
    double velocity[2]; // velocity in x and y (in m/s)
} CelestialBody;

double calculate_gravitational_force(CelestialBody* body1, CelestialBody* body2) {
    double dx = body2->position[0] - body1->position[0];
    double dy = body2->position[1] - body1->position[1];
    double distance = sqrt(dx * dx + dy * dy);
    
    if (distance == 0) {
        return 0;
    }

    return G * (body1->mass * body2->mass) / (distance * distance);
}

void update_velocity(CelestialBody* body, CelestialBody bodies[], int num_bodies, double time_step) {
    double force[2] = {0, 0};

    for (int i = 0; i < num_bodies; i++) {
        if (&bodies[i] != body) {
            double gravitational_force = calculate_gravitational_force(body, &bodies[i]);
            double direction[2] = {
                bodies[i].position[0] - body->position[0],
                bodies[i].position[1] - body->position[1]
            };
            double distance = sqrt(direction[0] * direction[0] + direction[1] * direction[1]);
            if (distance == 0) {
                continue;
            }
            force[0] += (direction[0] / distance) * gravitational_force;
            force[1] += (direction[1] / distance) * gravitational_force;
        }
    }

    body->velocity[0] += force[0] / body->mass * time_step;
    body->velocity[1] += force[1] / body->mass * time_step;
}

void update_position(CelestialBody* body, double time_step) {
    body->position[0] += body->velocity[0] * time_step;
    body->position[1] += body->velocity[1] * time_step;
}

void initialize_bodies(CelestialBody bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].mass = (rand() % 100 + 1) * 1e24; // mass between 1e24 kg and 1e26 kg
        bodies[i].position[0] = (rand() % 2000 - 1000) * 1e3; // position in range -1000 km to 1000 km
        bodies[i].position[1] = (rand() % 2000 - 1000) * 1e3; // position in range -1000 km to 1000 km
        bodies[i].velocity[0] = (rand() % 100 - 50) * 1e3; // velocity in range -50 km/s to 50 km/s
        bodies[i].velocity[1] = (rand() % 100 - 50) * 1e3; // velocity in range -50 km/s to 50 km/s
    }
}

void print_bodies(CelestialBody bodies[], int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d: Mass: %.2e kg, Position: (%.2e m, %.2e m), Velocity: (%.2e m/s, %.2e m/s)\n", 
               i, bodies[i].mass, bodies[i].position[0], bodies[i].position[1], bodies[i].velocity[0], bodies[i].velocity[1]);
    }
}

int main() {
    srand(time(NULL));
    
    CelestialBody bodies[MAX_BODIES];
    int num_bodies = 10; // Change as needed, max = MAX_BODIES
    double time_step = 10; // seconds
    double duration = 60 * 60; // simulate for 1 hour

    initialize_bodies(bodies, num_bodies);
    
    printf("Initial states of celestial bodies:\n");
    print_bodies(bodies, num_bodies);
    
    for (double t = 0; t < duration; t += time_step) {
        for (int i = 0; i < num_bodies; i++) {
            update_velocity(&bodies[i], bodies, num_bodies, time_step);
            update_position(&bodies[i], time_step);
        }
    }
    
    printf("\nFinal states of celestial bodies after %.0f seconds:\n", duration);
    print_bodies(bodies, num_bodies);
    
    return 0;
}