//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67430e-11  // gravitational constant
#define NUM_PLANETS 5  // number of planets in the simulation
#define SIMULATION_TIME 10000  // total simulation time in seconds
#define TIME_STEP 10  // time step in seconds

typedef struct {
    char name[20];
    double mass; // in kg
    double position[3]; // x, y, z coordinates
    double velocity[3]; // vx, vy, vz coordinates
} Planet;

void initialize_planets(Planet* planets) {
    // Initialize planets with random positions and velocities
    srand(time(NULL));
    
    // Example planets
    const char* names[NUM_PLANETS] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter"};
    const double masses[NUM_PLANETS] = {3.285e23, 4.867e24, 5.972e24, 6.417e23, 1.898e27};

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].mass = masses[i];
        
        // Random position
        planets[i].position[0] = (rand() % 2000000) - 1000000; // Random x in range [-1, 1] million km
        planets[i].position[1] = (rand() % 2000000) - 1000000; // Random y in range [-1, 1] million km
        planets[i].position[2] = (rand() % 2000000) - 1000000; // Random z in range [-1, 1] million km

        // Random velocity
        planets[i].velocity[0] = (rand() % 10000) - 5000; // Random vx in range [-5, 5] km/s
        planets[i].velocity[1] = (rand() % 10000) - 5000; // Random vy in range [-5, 5] km/s
        planets[i].velocity[2] = (rand() % 10000) - 5000; // Random vz in range [-5, 5] km/s
    }
}

void compute_gravitational_forces(Planet* planets, double forces[NUM_PLANETS][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        forces[i][0] = forces[i][1] = forces[i][2] = 0.0; // Reset forces
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dz = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(dx*dx + dy*dy + dz*dz);
                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                
                // Update forces based on direction
                forces[i][0] += force * (dx / distance);
                forces[i][1] += force * (dy / distance);
                forces[i][2] += force * (dz / distance);
            }
        }
    }
}

void update_positions(Planet* planets, double forces[NUM_PLANETS][3]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update velocity based on forces (F = ma -> a = F/m)
        planets[i].velocity[0] += (forces[i][0] / planets[i].mass) * TIME_STEP;
        planets[i].velocity[1] += (forces[i][1] / planets[i].mass) * TIME_STEP;
        planets[i].velocity[2] += (forces[i][2] / planets[i].mass) * TIME_STEP;
        
        // Update position based on velocity
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
        planets[i].position[2] += planets[i].velocity[2] * TIME_STEP;
    }
}

void print_planets(const Planet* planets) {
    printf("\nPlanet Simulation Status:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Name: %s, Mass: %.2e kg, Position: (%.2f, %.2f, %.2f) km, Velocity: (%.2f, %.2f, %.2f) km/s\n",
                planets[i].name, planets[i].mass, 
                planets[i].position[0], planets[i].position[1], planets[i].position[2],
                planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    double forces[NUM_PLANETS][3];
    
    initialize_planets(planets);
    
    for (int t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        compute_gravitational_forces(planets, forces);
        update_positions(planets, forces);
        if (t % 500 == 0) { // Print every 500 seconds
            print_planets(planets);
        }
    }
    
    return 0;
}