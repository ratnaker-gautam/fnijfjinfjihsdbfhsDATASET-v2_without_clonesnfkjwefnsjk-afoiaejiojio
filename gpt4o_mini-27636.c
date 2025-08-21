//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define G 6.67430e-11 // Gravitational constant
#define MAX_BODIES 100

typedef struct {
    char name[50];
    double mass; // in kg
    double position[3]; // x, y, z coordinates
    double velocity[3]; // vx, vy, vz
} CelestialBody;

CelestialBody bodies[MAX_BODIES];
int body_count = 0;

void add_body(const char *name, double mass, double x, double y, double z, double vx, double vy, double vz) {
    if (body_count >= MAX_BODIES) {
        printf("Maximum number of celestial bodies reached.\n");
        return;
    }
    
    strcpy(bodies[body_count].name, name);
    bodies[body_count].mass = mass;
    bodies[body_count].position[0] = x;
    bodies[body_count].position[1] = y;
    bodies[body_count].position[2] = z;
    bodies[body_count].velocity[0] = vx;
    bodies[body_count].velocity[1] = vy;
    bodies[body_count].velocity[2] = vz;
    
    body_count++;
}

void compute_gravity() {
    for (int i = 0; i < body_count; i++) {
        double force[3] = {0.0, 0.0, 0.0};

        for (int j = 0; j < body_count; j++) {
            if (i != j) {
                double dx = bodies[j].position[0] - bodies[i].position[0];
                double dy = bodies[j].position[1] - bodies[i].position[1];
                double dz = bodies[j].position[2] - bodies[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                
                // Avoid division by zero
                if (distance > 0) {
                    double F = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                    force[0] += F * (dx / distance);
                    force[1] += F * (dy / distance);
                    force[2] += F * (dz / distance);
                }
            }
        }

        // Update velocity (F = m*a => a = F/m)
        bodies[i].velocity[0] += force[0] / bodies[i].mass;
        bodies[i].velocity[1] += force[1] / bodies[i].mass;
        bodies[i].velocity[2] += force[2] / bodies[i].mass;
        
        // Update position
        bodies[i].position[0] += bodies[i].velocity[0];
        bodies[i].position[1] += bodies[i].velocity[1];
        bodies[i].position[2] += bodies[i].velocity[2];
    }
}

void print_bodies() {
    for (int i = 0; i < body_count; i++) {
        printf("Body: %s\n", bodies[i].name);
        printf("Mass: %.2e kg\n", bodies[i].mass);
        printf("Position: (%.2f, %.2f, %.2f)\n", bodies[i].position[0],
               bodies[i].position[1], bodies[i].position[2]);
        printf("Velocity: (%.2f, %.2f, %.2f)\n\n", bodies[i].velocity[0],
               bodies[i].velocity[1], bodies[i].velocity[2]);
    }
}

int main() {
    // Adding example celestial bodies
    add_body("Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    add_body("Moon", 7.348e22, 384400000.0, 0.0, 0.0, 0.0, 1.022e3, 0.0);
    
    printf("Initial state:\n");
    print_bodies();

    // Simulating gravity and updating positions over 10 time steps
    for (int time_step = 0; time_step < 10; time_step++) {
        compute_gravity();
        printf("After time step %d:\n", time_step + 1);
        print_bodies();
    }

    return 0;
}