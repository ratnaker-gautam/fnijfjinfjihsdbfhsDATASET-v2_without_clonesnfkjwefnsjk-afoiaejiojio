//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: protected
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1.0 // Time step for simulation
#define NUM_PLANETS 3  // Number of planets

typedef struct {
    char name[20];
    double mass; // in kg
    double position[2]; // (x, y) position
    double velocity[2]; // (vx, vy) velocity
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize some planets with fictional values
    snprintf(planets[0].name, sizeof(planets[0].name), "Planet A");
    planets[0].mass = 5.972e24; // Earth mass
    planets[0].position[0] = 0.0; // x
    planets[0].position[1] = 0.0; // y
    planets[0].velocity[0] = 0.0; // vx
    planets[0].velocity[1] = 0.0; // vy

    snprintf(planets[1].name, sizeof(planets[1].name), "Planet B");
    planets[1].mass = 6.4171e23; // Mars mass
    planets[1].position[0] = 1.5e11; // x
    planets[1].position[1] = 0.0; // y
    planets[1].velocity[0] = 0.0; // vx
    planets[1].velocity[1] = 24100.0; // vy

    snprintf(planets[2].name, sizeof(planets[2].name), "Planet C");
    planets[2].mass = 7.348e22; // Moon mass
    planets[2].position[0] = 3.84e8; // x
    planets[2].position[1] = 0.0; // y
    planets[2].velocity[0] = 0.0; // vx
    planets[2].velocity[1] = 1022.0; // vy
}

void update_position(Planet *planet) {
    planet->position[0] += planet->velocity[0] * TIME_STEP;
    planet->position[1] += planet->velocity[1] * TIME_STEP;
}

void compute_gravitational_forces(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double distance = sqrt(dx * dx + dy * dy);
                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);

                // Normalize direction
                double fx = force * (dx / distance);
                double fy = force * (dy / distance);

                // Update velocity based on force
                planets[i].velocity[0] += fx / planets[i].mass * TIME_STEP;
                planets[i].velocity[1] += fy / planets[i].mass * TIME_STEP;
            }
        }
    }
}

void print_planet_info(Planet planets[]) {
    printf("Planet Information:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Name: %s | Mass: %.2e kg | Position: (%.2e, %.2e) m | Velocity: (%.2e, %.2e) m/s\n", 
                planets[i].name, planets[i].mass, 
                planets[i].position[0], planets[i].position[1], 
                planets[i].velocity[0], planets[i].velocity[1]);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initialize_planets(planets);

    // Simulation loop
    for (int time_step = 0; time_step < 10; time_step++) {
        printf("Time Step: %d\n", time_step);
        print_planet_info(planets);
        
        compute_gravitational_forces(planets);
        for (int i = 0; i < NUM_PLANETS; i++) {
            update_position(&planets[i]);
        }
        
        // Add a separator for ease of reading
        printf("==============================================\n");
    }

    return 0;
}