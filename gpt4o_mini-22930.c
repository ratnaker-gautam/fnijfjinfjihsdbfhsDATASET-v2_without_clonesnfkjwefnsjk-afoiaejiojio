//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 1 // time step for the simulation in seconds
#define MAX_PLANETS 10

typedef struct {
    char name[30];
    double mass; // in kg
    double radius; // in meters
    double position[3]; // x, y, z positions
    double velocity[3]; // x, y, z velocities
} Planet;

void initialize_planet(Planet *planet, const char *name, double mass, double radius, double x, double y, double z) {
    strcpy(planet->name, name);
    planet->mass = mass;
    planet->radius = radius;
    planet->position[0] = x;
    planet->position[1] = y;
    planet->position[2] = z;
    planet->velocity[0] = 0;
    planet->velocity[1] = 0;
    planet->velocity[2] = 0;
}

void calculate_gravitational_force(Planet *p1, Planet *p2, double *force) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double dz = p2->position[2] - p1->position[2];
    
    double distance = sqrt(dx*dx + dy*dy + dz*dz);
    
    if (distance < (p1->radius + p2->radius)) {
        distance = p1->radius + p2->radius; // prevent collision
    }
    
    double f = (G * p1->mass * p2->mass) / (distance * distance);
    
    force[0] = f * (dx / distance);
    force[1] = f * (dy / distance);
    force[2] = f * (dz / distance);
}

void update_position(Planet *planet) {
    for (int i = 0; i < 3; i++) {
        planet->position[i] += planet->velocity[i] * TIME_STEP;
    }
}

void update_velocity(Planet *planet, double force[3]) {
    double acceleration[3];
    for (int i = 0; i < 3; i++) {
        acceleration[i] = force[i] / planet->mass;
        planet->velocity[i] += acceleration[i] * TIME_STEP;
    }
}

void print_planet_info(Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Position: (%.2f, %.2f, %.2f)\n", planet->position[0], planet->position[1], planet->position[2]);
    printf("Velocity: (%.2f, %.2f, %.2f)\n", planet->velocity[0], planet->velocity[1], planet->velocity[2]);
}

int main() {
    srand(time(NULL));

    Planet planets[MAX_PLANETS];
    int num_planets = 3;

    initialize_planet(&planets[0], "Earth", 5.972e24, 6371e3, 0, 0, 0);
    initialize_planet(&planets[1], "Mars", 6.417e23, 3389.5e3, 2.279e11, 0, 0);
    initialize_planet(&planets[2], "Venus", 4.867e24, 6051.8e3, 1.082e11, 0, 0);

    double forces[MAX_PLANETS][3] = {0};

    for (int time = 0; time < 100; time++) { // simulate for 100 seconds
        // Reset forces
        for (int i = 0; i < num_planets; i++) {
            forces[i][0] = forces[i][1] = forces[i][2] = 0;
        }

        // Calculate gravitational forces
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                double force[3];
                calculate_gravitational_force(&planets[i], &planets[j], force);
                forces[i][0] += force[0];
                forces[i][1] += force[1];
                forces[i][2] += force[2];
                forces[j][0] -= force[0]; // equal and opposite force
                forces[j][1] -= force[1];
                forces[j][2] -= force[2];
            }
        }

        // Update velocities and positions
        for (int i = 0; i < num_planets; i++) {
            update_velocity(&planets[i], forces[i]);
            update_position(&planets[i]);
            print_planet_info(&planets[i]);
            printf("\n");
        }

        printf("Time: %d seconds\n", time + 1);
        printf("========================================\n");
    }

    return 0;
}