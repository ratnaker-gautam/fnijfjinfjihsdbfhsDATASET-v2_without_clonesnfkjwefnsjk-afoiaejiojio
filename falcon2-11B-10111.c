//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: inquisitive
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Define variables
    double mass_earth = 5.972e24; // mass of Earth in kg
    double radius_earth = 6371e3; // radius of Earth in meters
    double mass_sun = 1.989e30; // mass of Sun in kg
    double radius_sun = 695700e3; // radius of Sun in meters
    double distance_earth_sun = 149597870700; // distance between Earth and Sun in meters

    // Calculate gravitational force
    double G = 6.674e-11; // gravitational constant
    double force_earth_sun = G * mass_sun / pow(distance_earth_sun, 2);
    double force_sun_earth = -force_earth_sun;

    // Calculate orbital velocity
    double orbital_velocity = sqrt(G * mass_sun / distance_earth_sun);

    // Calculate orbital period
    double period_earth = 2 * M_PI * sqrt(pow(radius_sun, 3) / pow(mass_sun, 3) + pow(radius_earth, 3) / pow(mass_earth, 3));

    // Calculate Kepler's third law
    double third_law = 4 * M_PI * pow(radius_sun, 3) / pow(mass_sun, 3);

    // Calculate speed of light
    double speed_light = 299792458; // speed of light in m/s

    // Calculate light travel time between Earth and Sun
    double light_travel_time = distance_earth_sun / speed_light;

    // Calculate time dilation factor
    double time_dilation = pow(1 / sqrt(1 - pow(orbital_velocity, 2)), 2);

    // Calculate relativistic effects
    double relativistic_effects = time_dilation * (1 - pow(orbital_velocity / speed_light, 2));

    // Print results
    printf("Gravitational force between Earth and Sun: %f\n", force_earth_sun);
    printf("Orbital velocity: %f m/s\n", orbital_velocity);
    printf("Orbital period of Earth: %f seconds\n", period_earth);
    printf("Kepler's third law: %f\n", third_law);
    printf("Light travel time between Earth and Sun: %f seconds\n", light_travel_time);
    printf("Time dilation factor: %f\n", time_dilation);
    printf("Relativistic effects: %f\n", relativistic_effects);

    return 0;
}