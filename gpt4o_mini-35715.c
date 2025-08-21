//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for the simulation
#define NUM_PLANETS 3 // Number of planets to simulate

typedef struct {
    char name[20];
    double mass; // in kg
    double pos[2]; // x, y position in meters
    double vel[2]; // x, y velocity in meters/second
} Planet;

void initialize_planet(Planet *planet, const char *name, double mass, double x, double y, double vx, double vy) {
    strncpy(planet->name, name, sizeof(planet->name));
    planet->mass = mass;
    planet->pos[0] = x;
    planet->pos[1] = y;
    planet->vel[0] = vx;
    planet->vel[1] = vy;
}

void update_planet(Planet *p, Planet planets[], int num_planets) {
    double ax[2] = {0.0, 0.0}; // Acceleration
    for (int i = 0; i < num_planets; i++) {
        if (strcmp(p->name, planets[i].name) != 0) {
            double dx = planets[i].pos[0] - p->pos[0];
            double dy = planets[i].pos[1] - p->pos[1];
            double distance = sqrt(dx * dx + dy * dy);
            if (distance > 0) { // Avoid division by zero
                double force = G * p->mass * planets[i].mass / (distance * distance);
                ax[0] += force * dx / (distance * p->mass);
                ax[1] += force * dy / (distance * p->mass);
            }
        }
    }
    p->vel[0] += ax[0] * TIME_STEP;
    p->vel[1] += ax[1] * TIME_STEP;
    p->pos[0] += p->vel[0] * TIME_STEP;
    p->pos[1] += p->vel[1] * TIME_STEP;
}

void print_planet_info(Planet *p) {
    printf("Planet: %s\n", p->name);
    printf("Mass: %.2e kg\n", p->mass);
    printf("Position: (%.2f, %.2f) m\n", p->pos[0], p->pos[1]);
    printf("Velocity: (%.2f, %.2f) m/s\n", p->vel[0], p->vel[1]);
    printf("----------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    
    // Initialize planets
    initialize_planet(&planets[0], "Earth", 5.972e24, 0.0, 0.0, 0.0, 0.0);
    initialize_planet(&planets[1], "Moon", 7.348e22, 384400000.0, 0.0, 0.0, 1022.0);
    initialize_planet(&planets[2], "Mars", 6.417e23, 227940000000.0, 0.0, 0.0, 24130.0);

    // Simulation loop
    for (int step = 0; step < 1000; step++) {
        printf("Step: %d\n", step);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_planet(&planets[i], planets, NUM_PLANETS);
            print_planet_info(&planets[i]);
        }
        usleep(500000); // Delay to make output readable
    }

    return 0;
}