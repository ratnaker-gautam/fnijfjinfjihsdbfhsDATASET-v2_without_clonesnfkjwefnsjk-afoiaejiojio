//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // gravitational constant
#define PI 3.14159265358979323846
#define MAX_PLANETS 10

typedef struct {
    char name[30];
    double mass; // kg
    double position[2]; // x, y coordinates in meters
    double velocity[2]; // vx, vy in m/s
} Planet;

void initialize_planet(Planet *planet, const char *name, double mass, double x, double y, double vx, double vy) {
    snprintf(planet->name, sizeof(planet->name), "%s", name);
    planet->mass = mass;
    planet->position[0] = x;
    planet->position[1] = y;
    planet->velocity[0] = vx;
    planet->velocity[1] = vy;
}

void print_planet_info(const Planet *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Mass: %.2e kg\n", planet->mass);
    printf("Position: (%.2f, %.2f) m\n", planet->position[0], planet->position[1]);
    printf("Velocity: (%.2f, %.2f) m/s\n", planet->velocity[0], planet->velocity[1]);
}

double calculate_gravitational_force(const Planet *p1, const Planet *p2) {
    double distance_x = p2->position[0] - p1->position[0];
    double distance_y = p2->position[1] - p1->position[1];
    double distance = sqrt(distance_x * distance_x + distance_y * distance_y);

    if (distance == 0) return 0;

    return (G * p1->mass * p2->mass) / (distance * distance);
}

void update_planet_velocity(Planet *planet, const Planet *other, double time_step) {
    double distance_x = other->position[0] - planet->position[0];
    double distance_y = other->position[1] - planet->position[1];
    double distance = sqrt(distance_x * distance_x + distance_y * distance_y);
    
    if (distance == 0) return; // Avoid division by zero

    double force = calculate_gravitational_force(planet, other);
    double accel = force / planet->mass; // acceleration due to gravity

    // Update velocity based on direction of the other planet
    planet->velocity[0] += accel * (distance_x / distance) * time_step;
    planet->velocity[1] += accel * (distance_y / distance) * time_step;
}

void update_planet_position(Planet *planet, double time_step) {
    planet->position[0] += planet->velocity[0] * time_step;
    planet->position[1] += planet->velocity[1] * time_step;
}

void simulate(Planet planets[], int num_planets, double time_step, int steps) {
    for (int step = 0; step < steps; step++) {
        for (int i = 0; i < num_planets; i++) {
            // Reset velocities before recalculating
            for (int j = 0; j < num_planets; j++) {
                if (i != j) {
                    update_planet_velocity(&planets[i], &planets[j], time_step);
                }
            }
            update_planet_position(&planets[i], time_step);
        }
        printf("Step %d:\n", step + 1);
        for (int i = 0; i < num_planets; i++) {
            print_planet_info(&planets[i]);
            printf("\n");
        }
        printf("--------------------------------\n");
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    int num_planets = 0;

    // Initialize some planets
    initialize_planet(&planets[num_planets++], "Earth", 5.972e24, 0, 0, 0, 0);
    initialize_planet(&planets[num_planets++], "Moon", 7.342e22, 384400000, 0, 0, 1022);
    initialize_planet(&planets[num_planets++], "Mars", 6.4171e23, 227940000000, 0, 0, 24077);

    double time_step = 1000; // seconds
    int simulation_steps = 10; // number of steps to simulate

    simulate(planets, num_planets, time_step, simulation_steps);

    return 0;
}