//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define G 6.67430e-11 // Gravitational Constant
#define PI 3.14159265358979323846
#define NUM_PLANETS 5

typedef struct {
    char name[20];
    double mass; // in kg
    double radius; // in meters
    double distance; // distance from the sun (in meters)
    double angle; // current angle (in radians)
} Planet;

void initialize_planets(Planet planets[]) {
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].mass = 3.285e23; // kg
    planets[0].radius = 2.4397e6; // meters
    planets[0].distance = 5.791e10; // meters
    planets[0].angle = ((rand() % 360) * PI) / 180; // random angle

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].mass = 4.867e24; // kg
    planets[1].radius = 6.0518e6; // meters
    planets[1].distance = 1.082e11; // meters
    planets[1].angle = ((rand() % 360) * PI) / 180; // random angle

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].mass = 5.972e24; // kg
    planets[2].radius = 6.371e6; // meters
    planets[2].distance = 1.496e11; // meters
    planets[2].angle = ((rand() % 360) * PI) / 180; // random angle

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].mass = 6.417e23; // kg
    planets[3].radius = 3.3895e6; // meters
    planets[3].distance = 2.279e11; // meters
    planets[3].angle = ((rand() % 360) * PI) / 180; // random angle

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].mass = 1.898e27; // kg
    planets[4].radius = 6.9911e7; // meters
    planets[4].distance = 7.785e11; // meters
    planets[4].angle = ((rand() % 360) * PI) / 180; // random angle
}

void calculate_gravitational_force(Planet *p1, Planet *p2) {
    double force;
    double distance_squared;

    distance_squared = pow(p2->distance - p1->distance, 2);
    force = (G * p1->mass * p2->mass) / distance_squared;

    printf("Gravitational force between %s and %s: %.2e N\n", 
            p1->name, p2->name, force);
}

void simulate_planet_motion(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (2 * PI) / (365.25 * (i + 1)); // Simulate annual motion
        planets[i].distance += 0; // Placeholder for distance change

        // Calculate position
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        
        printf("Position of %s -> X: %.2f m, Y: %.2f m\n", 
                planets[i].name, x, y);
    }    
}

int main() {
    Planet planets[NUM_PLANETS];

    srand(time(0)); // Seed for randomization
    initialize_planets(planets);

    printf("Initial State of Planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s, Mass: %.2e kg, Radius: %.2e m, Distance: %.2e m\n", 
                planets[i].name, planets[i].mass, planets[i].radius, planets[i].distance);
    }

    printf("\nCalculating Gravitational Forces:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        for (int j = i + 1; j < NUM_PLANETS; j++) {
            calculate_gravitational_force(&planets[i], &planets[j]);
        }
    }

    printf("\nSimulating Planetary Motion:\n");
    simulate_planet_motion(planets);

    return 0;
}