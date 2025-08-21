//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define GRAVITATIONAL_CONSTANT 6.67430e-11  // in m^3 kg^-1 s^-2
#define EARTH_MASS 5.972e24  // in kg
#define EARTH_RADIUS 6371  // in m

// Function prototypes
void simulate_gravity(float planet1_mass, float planet1_radius, float planet2_mass, float planet2_radius);

// Main function
int main() {
    // Inputs
    float planet1_mass, planet1_radius, planet2_mass, planet2_radius;

    // Read inputs
    printf("Enter the masses of the planets (in kg): ");
    scanf("%f %f", &planet1_mass, &planet2_mass);
    printf("Enter the radii of the planets (in m): ");
    scanf("%f %f", &planet1_radius, &planet2_radius);

    // Calculate gravitational force
    float planet1_gravitational_force = GRAVITATIONAL_CONSTANT * planet1_mass * planet2_mass / pow(pow(planet1_radius, 3) + pow(planet2_radius, 3), 1.5);
    float planet2_gravitational_force = planet1_gravitational_force;

    // Calculate escape velocities
    float planet1_escape_velocity = sqrt(2 * GRAVITATIONAL_CONSTANT * planet1_mass / planet1_radius);
    float planet2_escape_velocity = sqrt(2 * GRAVITATIONAL_CONSTANT * planet2_mass / planet2_radius);

    // Calculate gravitational pulls
    float planet1_pull = planet1_gravitational_force / planet1_escape_velocity;
    float planet2_pull = planet2_gravitational_force / planet2_escape_velocity;

    // Outputs
    printf("Gravitational force between the planets: %f\n", planet1_gravitational_force);
    printf("Escape velocity of planet 1: %f\n", planet1_escape_velocity);
    printf("Gravitational pull of planet 1: %f\n", planet1_pull);
    printf("Escape velocity of planet 2: %f\n", planet2_escape_velocity);
    printf("Gravitational pull of planet 2: %f\n", planet2_pull);

    return 0;
}

// Function to simulate the gravitational interaction between two planets
void simulate_gravity(float planet1_mass, float planet1_radius, float planet2_mass, float planet2_radius) {
    // Calculate gravitational force
    float planet1_gravitational_force = GRAVITATIONAL_CONSTANT * planet1_mass * planet2_mass / pow(pow(planet1_radius, 3) + pow(planet2_radius, 3), 1.5);
    float planet2_gravitational_force = planet1_gravitational_force;

    // Calculate escape velocities
    float planet1_escape_velocity = sqrt(2 * GRAVITATIONAL_CONSTANT * planet1_mass / planet1_radius);
    float planet2_escape_velocity = sqrt(2 * GRAVITATIONAL_CONSTANT * planet2_mass / planet2_radius);

    // Calculate gravitational pulls
    float planet1_pull = planet1_gravitational_force / planet1_escape_velocity;
    float planet2_pull = planet2_gravitational_force / planet2_escape_velocity;

    // Outputs
    printf("Gravitational force between the planets: %f\n", planet1_gravitational_force);
    printf("Escape velocity of planet 1: %f\n", planet1_escape_velocity);
    printf("Gravitational pull of planet 1: %f\n", planet1_pull);
    printf("Escape velocity of planet 2: %f\n", planet2_escape_velocity);
    printf("Gravitational pull of planet 2: %f\n", planet2_pull);
}