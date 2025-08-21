//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // gravitational constant
#define TIME_STEP 1000 // time step in seconds
#define NUM_PLANETS 3 // number of planets

typedef struct {
    char name[20];
    double mass;      // mass in kg
    double position[3]; // position [x, y, z] in meters
    double velocity[3]; // velocity [vx, vy, vz] in meters/second
} Planet;

// Function declarations
void update_planet_positions(Planet *planets, int num_planets);
void calculate_gravitational_forces(Planet *planets, int num_planets);
void print_planet_status(Planet *planets, int num_planets);

int main() {
    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, {0, 0, 0}, {0, 0, 0}},
        {"Moon", 7.342e22, {384400000, 0, 0}, {0, 1022, 0}}, // initial velocity to be in orbit
        {"Mars", 6.4171e23, {227940000000, 0, 0}, {0, 24000, 0}}  // Mars moving at some arbitrary velocity
    };

    for (int step = 0; step < 100000; step++) { // simulate for 100000 time steps
        calculate_gravitational_forces(planets, NUM_PLANETS);
        update_planet_positions(planets, NUM_PLANETS);
        print_planet_status(planets, NUM_PLANETS);
    }

    return 0;
}

void calculate_gravitational_forces(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = 0; j < num_planets; j++) {
            if (i != j) {
                double dx = planets[j].position[0] - planets[i].position[0];
                double dy = planets[j].position[1] - planets[i].position[1];
                double dz = planets[j].position[2] - planets[i].position[2];
                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                if (distance > 0) {
                    double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                    double ax = force * dx / (planets[i].mass * distance);
                    double ay = force * dy / (planets[i].mass * distance);
                    double az = force * dz / (planets[i].mass * distance);
                    planets[i].velocity[0] += ax * TIME_STEP;
                    planets[i].velocity[1] += ay * TIME_STEP;
                    planets[i].velocity[2] += az * TIME_STEP;
                }
            }
        }
    }
}

void update_planet_positions(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        planets[i].position[0] += planets[i].velocity[0] * TIME_STEP;
        planets[i].position[1] += planets[i].velocity[1] * TIME_STEP;
        planets[i].position[2] += planets[i].velocity[2] * TIME_STEP;
    }
}

void print_planet_status(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %s --> Position: (%.2e, %.2e, %.2e) m | Velocity: (%.2e, %.2e, %.2e) m/s\n",
               planets[i].name, planets[i].position[0], planets[i].position[1], planets[i].position[2],
               planets[i].velocity[0], planets[i].velocity[1], planets[i].velocity[2]);
    }
    printf("\n");
}