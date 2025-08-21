//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: systematic
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 9.81  // Gravitational acceleration (m/s^2)

// Structure to represent a celestial object
typedef struct {
    char name[20];
    double mass;   // Mass in kg
    double radius; // Radius in m
    double distance; // Distance from the center of a planet (in m)
} CelestialObject;

// Function to calculate the gravitational force between two objects
double calculate_gravitational_force(CelestialObject obj1, CelestialObject obj2) {
    double force = (G * obj1.mass * obj2.mass) / (obj2.distance * obj2.distance);
    return force;
}

// Function to simulate the gravitational attraction between objects
void simulate_gravity(CelestialObject objects[], int num_objects, double time_step, double total_time) {
    for (double t = 0; t <= total_time; t += time_step) {
        printf("Time: %.2f seconds\n", t);
        for (int i = 0; i < num_objects; i++) {
            double force = 0;
            for (int j = 0; j < num_objects; j++) {
                if (i != j) {
                    force += calculate_gravitational_force(objects[i], objects[j]);
                }
            }
            printf("Gravitational force on %s: %.2f N\n", objects[i].name, force);
        }
        printf("\n");
    }
}

int main() {
    // Create an array of celestial objects
    CelestialObject objects[3];

    // Initialize Planet 1
    strcpy(objects[0].name, "Earth");
    objects[0].mass = 5.972e24; // kg
    objects[0].radius = 6371e3; // m
    objects[0].distance = objects[0].radius; // Distance from its center

    // Initialize Planet 2
    strcpy(objects[1].name, "Moon");
    objects[1].mass = 7.342e22; // kg
    objects[1].radius = 1737e3; // m
    objects[1].distance = 384400e3; // Average distance from Earth to Moon

    // Initialize Planet 3
    strcpy(objects[2].name, "Mars");
    objects[2].mass = 6.417e23; // kg
    objects[2].radius = 3389e3; // m
    objects[2].distance = 225e9; // Average distance from Earth to Mars

    double time_step = 0.1; // Simulation time step in seconds
    double total_time = 1.0; // Total simulation time in seconds

    // Start the gravity simulation
    simulate_gravity(objects, 3, time_step, total_time);

    return 0;
}