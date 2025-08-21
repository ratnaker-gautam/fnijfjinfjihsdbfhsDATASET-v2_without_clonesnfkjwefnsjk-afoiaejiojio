//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: medieval
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10

typedef struct {
    char name[30];
    double mass;  // in kilograms
    double radius; // in meters
    double position[3]; // x, y, z coordinates in meters
} Planet;

typedef struct {
    double G; // Gravitational constant
    double time_step; // time step for simulation
} SimulationSettings;

void initialize_planet(Planet *p, const char *name, double mass, double radius, double x, double y, double z) {
    strcpy(p->name, name);
    p->mass = mass;
    p->radius = radius;
    p->position[0] = x;
    p->position[1] = y;
    p->position[2] = z;
}

double calculate_gravitational_force(Planet *p1, Planet *p2) {
    double distance, force;

    distance = sqrt(pow(p2->position[0] - p1->position[0], 2) +
                    pow(p2->position[1] - p1->position[1], 2) +
                    pow(p2->position[2] - p1->position[2], 2));

    if (distance == 0) return 0;

    force = (p1->mass * p2->mass) / (distance * distance);
    return force;
}

void display_planet_info(Planet *p) {
    printf("Planet Name: %s\n", p->name);
    printf("Mass: %.2e kg\n", p->mass);
    printf("Radius: %.2f m\n", p->radius);
    printf("Position: (%.2f, %.2f, %.2f) m\n\n", p->position[0], p->position[1], p->position[2]);
}

void simulate_gravity(Planet *planets, int num_planets, SimulationSettings *settings) {
    double force, total_force[MAX_PLANETS][3];
    int i, j, step;

    for (step = 0; step < 100; step++) { // Simulate for 100 time steps
        for (i = 0; i < num_planets; i++) {
            for (j = 0; j < 3; j++) {
                total_force[i][j] = 0.0; // Reset force vector
            }
        }

        for (i = 0; i < num_planets; i++) {
            for (j = 0; j < num_planets; j++) {
                if (i != j) {
                    force = calculate_gravitational_force(&planets[i], &planets[j]);
                    double dx = planets[j].position[0] - planets[i].position[0];
                    double dy = planets[j].position[1] - planets[i].position[1];
                    double dz = planets[j].position[2] - planets[i].position[2];
                    double distance = sqrt(dx * dx + dy * dy + dz * dz);

                    // Force components
                    total_force[i][0] += (force * dx / distance);
                    total_force[i][1] += (force * dy / distance);
                    total_force[i][2] += (force * dz / distance);
                }
            }
        }

        // Update positions based on total force (F = ma -> a = F/m)
        for (i = 0; i < num_planets; i++) {
            planets[i].position[0] += (total_force[i][0] / planets[i].mass) * settings->time_step;
            planets[i].position[1] += (total_force[i][1] / planets[i].mass) * settings->time_step;
            planets[i].position[2] += (total_force[i][2] / planets[i].mass) * settings->time_step;
        }

        // Display planet info at each time step
        printf("After time step %d:\n", step + 1);
        for (i = 0; i < num_planets; i++) {
            display_planet_info(&planets[i]);
        }
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    SimulationSettings settings;

    settings.G = 6.67430e-11; // Gravitational constant
    settings.time_step = 1.0; // 1 second

    // Initialize the planets
    initialize_planet(&planets[0], "Earth", 5.972e24, 6371e3, 0, 0, 0);
    initialize_planet(&planets[1], "Mars", 6.417e23, 3389.5e3, 227.9e9, 0, 0);
    initialize_planet(&planets[2], "Venus", 4.867e24, 6051.8e3, 108.2e9, 0, 0);
    // Add more planets as needed

    simulate_gravity(planets, 3, &settings);

    return 0;
}