//LLAMA2-13B DATASET v1.0 Category: Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159
#define EULER_MARGIN 1e-6

// Define a structure to hold planetary data
typedef struct {
    double mass;
    double radius;
    double surface_gravity;
} planet;

// Function to calculate the surface gravity of a planet
double calculate_surface_gravity(planet *p) {
    return (p->mass / (p->radius * PI)) * (p->radius * PI);
}

// Function to calculate the escape velocity of a planet
double calculate_escape_velocity(planet *p) {
    return sqrt(2 * PI * p->mass / (p->radius * p->radius));
}

// Function to calculate the orbital period of a planet
double calculate_orbital_period(planet *p, double distance) {
    return 2 * PI * p->mass / (distance * calculate_escape_velocity(p));
}

// Function to calculate the semi-major axis of an orbit
double calculate_semi_major_axis(planet *p, double distance) {
    return distance / (2 * calculate_orbital_period(p, distance));
}

int main() {
    // Define a planet with mass 5.97 x 10^24 kg and radius 6.37 x 10^6 m
    planet earth = {5.97e24, 6.37e6, 9.8};

    // Calculate the surface gravity of Earth
    double surface_gravity_earth = calculate_surface_gravity(&earth);
    printf("Surface gravity of Earth: %f m/s^2\n", surface_gravity_earth);

    // Calculate the escape velocity of Earth
    double escape_velocity_earth = calculate_escape_velocity(&earth);
    printf("Escape velocity of Earth: %f m/s\n", escape_velocity_earth);

    // Calculate the orbital period of a satellite in Earth orbit
    double distance = 20000; // 20,000 km
    double orbital_period = calculate_orbital_period(&earth, distance);
    printf("Orbital period of satellite in Earth orbit: %f seconds\n", orbital_period);

    // Calculate the semi-major axis of the Earth's orbit
    double semi_major_axis = calculate_semi_major_axis(&earth, distance);
    printf("Semi-major axis of Earth's orbit: %f m\n", semi_major_axis);

    return 0;
}