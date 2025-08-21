//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational constant
#define DT 1.0 // Time step in seconds
#define NUM_PLANETS 5

typedef struct {
    char name[20];
    double mass; // in kg
    double pos[2]; // x, y coordinates
    double vel[2]; // velocity in x, y directions
} Planet;

void update_positions(Planet* planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].pos[0] += planets[i].vel[0] * DT;
        planets[i].pos[1] += planets[i].vel[1] * DT;
    }
}

void apply_gravity(Planet* planets) {
    double forces[NUM_PLANETS][2] = {0};

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].pos[0] - planets[i].pos[0];
                double dy = planets[j].pos[1] - planets[i].pos[1];
                double distance = sqrt(dx * dx + dy * dy);
                if (distance == 0) continue; // Avoid division by zero
                
                double force = G * planets[i].mass * planets[j].mass / (distance * distance);
                forces[i][0] += force * (dx / distance);
                forces[i][1] += force * (dy / distance);
            }
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].vel[0] += forces[i][0] / planets[i].mass * DT;
        planets[i].vel[1] += forces[i][1] / planets[i].mass * DT;
    }
}

void initialize_planets(Planet* planets) {
    // Random initialization of planet properties
    const char* names[NUM_PLANETS] = {"Earth", "Mars", "Jupiter", "Saturn", "Venus"};
    srand(time(NULL));
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, 20, "%s", names[i]);
        planets[i].mass = (rand() % 100 + 1) * 5.972e24 / 100; // Random mass up to 5.972e24 kg
        planets[i].pos[0] = rand() % 100 - 50; // Random position X (-50 to 50)
        planets[i].pos[1] = rand() % 100 - 50; // Random position Y (-50 to 50)
        planets[i].vel[0] = (rand() % 100 - 50) / 10.0; // Random velocity X
        planets[i].vel[1] = (rand() % 100 - 50) / 10.0; // Random velocity Y
    }
}

void print_planets(const Planet* planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s | Mass: %.2e kg | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", 
               planets[i].name, planets[i].mass, planets[i].pos[0], planets[i].pos[1], planets[i].vel[0], planets[i].vel[1]);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);
    
    for (int t = 0; t < 100; t++) {
        printf("\nTime: %d seconds\n", t);
        print_planets(planets);
        apply_gravity(planets);
        update_positions(planets);
    }
    
    return 0;
}