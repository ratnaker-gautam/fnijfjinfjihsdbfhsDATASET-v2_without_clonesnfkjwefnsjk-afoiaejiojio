//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the mass of the Earth in kilograms.
#define EARTH_MASS 5.972e24

// Define the gravitational constant in meters cubed per kilogram per second squared.
#define GRAVITATIONAL_CONSTANT 6.674e-11

// Define the time step in seconds.
#define TIME_STEP 1

// Define the maximum number of planets.
#define MAX_PLANETS 10

// Define the structure of a planet.
typedef struct {
    double mass; // Mass in kilograms
    double x; // X-coordinate in meters
    double y; // Y-coordinate in meters
    double z; // Z-coordinate in meters
    double vx; // X-velocity in meters per second
    double vy; // Y-velocity in meters per second
    double vz; // Z-velocity in meters per second
} Planet;

// Create an array of planets.
Planet planets[MAX_PLANETS];

// Initialize the planets.
void initialize_planets() {
    // Set the mass of the Earth.
    planets[0].mass = EARTH_MASS;
    
    // Set the initial position and velocity of the Earth.
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].z = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;
    planets[0].vz = 0;

    // Set the mass, position, and velocity of the other planets.
    planets[1].mass = 1e24; // Moon
    planets[1].x = 3.844e8;
    planets[1].y = 0;
    planets[1].z = 0;
    planets[1].vx = 1000;
    planets[1].vy = 0;
    planets[1].vz = 0;
    
    planets[2].mass = 1e25; // Mars
    planets[2].x = 2.279e11;
    planets[2].y = 0;
    planets[2].z = 0;
    planets[2].vx = 2000;
    planets[2].vy = 0;
    planets[2].vz = 0;
    
    // Add more planets here...
}

// Calculate the gravitational force between two planets.
void calculate_gravitational_force(Planet *p1, Planet *p2) {
    // Calculate the distance between the two planets.
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    
    // Calculate the gravitational force between the two planets.
    double force = GRAVITATIONAL_CONSTANT * p1->mass * p2->mass / (distance * distance);
    
    // Apply the gravitational force to the two planets.
    p1->vx += force * dx / distance * TIME_STEP;
    p1->vy += force * dy / distance * TIME_STEP;
    p1->vz += force * dz / distance * TIME_STEP;
    p2->vx -= force * dx / distance * TIME_STEP;
    p2->vy -= force * dy / distance * TIME_STEP;
    p2->vz -= force * dz / distance * TIME_STEP;
}

// Update the positions and velocities of the planets.
void update_planets() {
    // Calculate the gravitational force between each pair of planets.
    for (int i = 0; i < MAX_PLANETS; i++) {
        for (int j = i + 1; j < MAX_PLANETS; j++) {
            calculate_gravitational_force(&planets[i], &planets[j]);
        }
    }
    
    // Update the positions and velocities of the planets.
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].x += planets[i].vx * TIME_STEP;
        planets[i].y += planets[i].vy * TIME_STEP;
        planets[i].z += planets[i].vz * TIME_STEP;
    }
}

// Print the positions and velocities of the planets.
void print_planets() {
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet %d: (x, y, z) = (%f, %f, %f), (vx, vy, vz) = (%f, %f, %f)\n", 
               i, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }
}

// Main function.
int main() {
    // Initialize the planets.
    initialize_planets();
    
    // Update the positions and velocities of the planets for 100 time steps.
    for (int i = 0; i < 100; i++) {
        update_planets();
    }
    
    // Print the positions and velocities of the planets.
    print_planets();
    
    return 0;
}