//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 5
#define G 6.67430e-11  // Gravitational constant

typedef struct {
    char name[20];
    double mass; // in kg
    double x;    // position x in meters
    double y;    // position y in meters
    double vx;   // velocity x in meters/second
    double vy;   // velocity y in meters/second
} Planet;

void initialize_planets(Planet planets[]);
void update_positions(Planet planets[], double delta_time);
void calculate_gravitational_forces(Planet planets[], double delta_time);
void print_planets(Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    double delta_time = 1.0; // Time step

    initialize_planets(planets);
    
    for (int i = 0; i < 100; i++) {  // Simulate for 100 time steps
        calculate_gravitational_forces(planets, delta_time);
        update_positions(planets, delta_time);
        print_planets(planets);
        printf("\n");
    }

    return 0;
}

void initialize_planets(Planet planets[]) {
    const char* names[NUM_PLANETS] = {"Earth", "Mars", "Jupiter", "Venus", "Saturn"};
    double masses[NUM_PLANETS] = {5.972e24, 6.417e23, 1.898e27, 4.867e24, 5.683e26}; // masses in kg
    double initial_positions[NUM_PLANETS][2] = {
        {0, 0},
        {227.9e9, 0},  // Mars
        {778.5e9, 0},  // Jupiter
        {108.2e9, 0},  // Venus
        {1.434e12, 0}  // Saturn
    };
    double initial_velocities[NUM_PLANETS][2] = {
        {0, 0},
        {0, 24000},    // Mars velocity
        {0, 13000},    // Jupiter velocity
        {0, 35000},    // Venus velocity
        {0, 10000}     // Saturn velocity
    };

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].mass = masses[i];
        planets[i].x = initial_positions[i][0];
        planets[i].y = initial_positions[i][1];
        planets[i].vx = initial_velocities[i][0];
        planets[i].vy = initial_velocities[i][1];
    }
}

void update_positions(Planet planets[], double delta_time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].x += planets[i].vx * delta_time;
        planets[i].y += planets[i].vy * delta_time;
    }
}

void calculate_gravitational_forces(Planet planets[], double delta_time) {
    double ax[NUM_PLANETS] = {0};
    double ay[NUM_PLANETS] = {0};

    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            if (i != j) {
                double dx = planets[j].x - planets[i].x;
                double dy = planets[j].y - planets[i].y;
                double distance = sqrt(dx * dx + dy * dy);
                
                // Avoid division by zero
                if (distance == 0) continue;

                double force = (G * planets[i].mass * planets[j].mass) / (distance * distance);
                ax[i] += force * (dx / distance) / planets[i].mass;
                ay[i] += force * (dy / distance) / planets[i].mass;
            }
        }
    }

    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].vx += ax[i] * delta_time;
        planets[i].vy += ay[i] * delta_time;
    }
}

void print_planets(Planet planets[]) {
    printf("Time step:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s - Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", 
               planets[i].name, planets[i].x, planets[i].y, planets[i].vx, planets[i].vy);
    }
}