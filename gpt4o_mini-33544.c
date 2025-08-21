//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11   // Gravitational constant

typedef struct {
    char name[20];
    double mass;       // Mass of the planet (in kg)
    double position[3]; // Position in 3D space (x, y, z)
    double velocity[3]; // Velocity vector (vx, vy, vz)
} Planet;

void initialize_planet(Planet *p, const char *name, double mass, double x, double y, double z, double vx, double vy, double vz) {
    strncpy(p->name, name, sizeof(p->name) - 1);
    p->mass = mass;
    p->position[0] = x;
    p->position[1] = y;
    p->position[2] = z;
    p->velocity[0] = vx;
    p->velocity[1] = vy;
    p->velocity[2] = vz;
}

void print_planet(const Planet *p) {
    printf("Planet Name: %s\n", p->name);
    printf("Mass: %e kg\n", p->mass);
    printf("Position: (%.2f, %.2f, %.2f)\n", p->position[0], p->position[1], p->position[2]);
    printf("Velocity: (%.2f, %.2f, %.2f)\n", p->velocity[0], p->velocity[1], p->velocity[2]);
}

void update_velocity(Planet *p, double dt) {
    // Update velocity based on gravitational forces from other planets
    // For simplicity, this example assumes a single planet; adjust as needed.
}

void update_position(Planet *p, double dt) {
    p->position[0] += p->velocity[0] * dt;
    p->position[1] += p->velocity[1] * dt;
    p->position[2] += p->velocity[2] * dt;
}

double compute_gravitational_force(const Planet *p1, const Planet *p2) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    double dz = p2->position[2] - p1->position[2];
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    
    if (distance == 0) return 0; // Avoid division by zero

    return (G * p1->mass * p2->mass) / (distance * distance);
}

void simulate_gravity(Planet *planets, int num_planets, double dt) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                double force = compute_gravitational_force(&planets[i], &planets[j]);
                // Apply force to update velocity (simplified, ignore direction for this example)
                planets[i].velocity[0] += force / planets[i].mass * dt;
                planets[i].velocity[1] += force / planets[i].mass * dt;
                planets[i].velocity[2] += force / planets[i].mass * dt;
            }
        }
        update_position(&planets[i], dt);
    }
}

int main() {
    Planet planets[2];
    double dt = 1.0; // Time step in seconds

    // Initialize planets
    initialize_planet(&planets[0], "Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    initialize_planet(&planets[1], "Moon", 7.348e22, 384400000.0, 0.0, 0.0, 0.0, 1.023, 0.0);

    // Simulation loop
    for (int t = 0; t < 10; t++) {
        printf("Time: %d seconds\n", t);
        simulate_gravity(planets, 2, dt);
        for (int i = 0; i < 2; i++) {
            print_planet(&planets[i]);
        }
        printf("\n");
    }

    return 0;
}