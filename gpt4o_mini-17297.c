//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: brave
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLANETS 5
#define G 6.67430e-11 // Gravitational constant

typedef struct {
    char name[20];
    double mass; // in kilograms
    double radius; // in meters
    double position[3]; // x, y, z coordinates
    double velocity[3]; // vx, vy, vz velocities
} Planet;

void initialize_planet(Planet *planet, const char *name, double mass, double radius, 
                       double x, double y, double z, double vx, double vy, double vz) {
    strcpy(planet->name, name);
    planet->mass = mass;
    planet->radius = radius;
    planet->position[0] = x;
    planet->position[1] = y;
    planet->position[2] = z;
    planet->velocity[0] = vx;
    planet->velocity[1] = vy;
    planet->velocity[2] = vz;
}

void update_velocity(Planet *p1, Planet *p2, double time_step) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double dz = p2->position[2] - p1->position[2];
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    
    if (distance > 0) {
        double force = (G * p1->mass * p2->mass) / (distance * distance);
        double ax = force / p1->mass * (dx / distance);
        double ay = force / p1->mass * (dy / distance);
        double az = force / p1->mass * (dz / distance);
        
        p1->velocity[0] += ax * time_step;
        p1->velocity[1] += ay * time_step;
        p1->velocity[2] += az * time_step;
    }
}

void update_position(Planet *planet, double time_step) {
    planet->position[0] += planet->velocity[0] * time_step;
    planet->position[1] += planet->velocity[1] * time_step;
    planet->position[2] += planet->velocity[2] * time_step;
}

void print_planet_info(const Planet *planet, int step) {
    printf("Time Step %d: %s | Position: (%.2f, %.2f, %.2f) | Velocity: (%.2f, %.2f, %.2f)\n", 
           step, planet->name, 
           planet->position[0], planet->position[1], planet->position[2], 
           planet->velocity[0], planet->velocity[1], planet->velocity[2]);
}

int main() {
    Planet planets[NUM_PLANETS];
    double time_step = 1.0; // 1 second
    int simulation_time = 10; // Total simulation time in seconds
    int steps = simulation_time / time_step;

    // Initialize planets
    initialize_planet(&planets[0], "Earth", 5.972e24, 6371e3, 0, 0, 0, 0, 0, 0);
    initialize_planet(&planets[1], "Mars", 6.4171e23, 3389.5e3, 2.279e11, 0, 0, 0, 24080, 0);
    initialize_planet(&planets[2], "Venus", 4.8675e24, 6051.8e3, 1.082e11, 0, 0, 0, 35000, 0);
    initialize_planet(&planets[3], "Jupiter", 1.898e27, 69911e3, 7.785e11, 0, 0, 0, 13000, 0);
    initialize_planet(&planets[4], "Saturn", 5.683e26, 58232e3, 1.429e12, 0, 0, 0, 9600, 0);

    for (int step = 0; step < steps; step++) {
        // Update velocities based on gravitational attraction between each pair of planets
        for (int i = 0; i < NUM_PLANETS; i++) {
            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    update_velocity(&planets[i], &planets[j], time_step);
                }
            }
        }
        
        // Update positions based on current velocities
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_position(&planets[i], time_step);
            print_planet_info(&planets[i], step);
        }

        printf("\n");
    }

    return 0;
}