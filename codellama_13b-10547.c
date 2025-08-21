//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Sherlock Holmes
// Planet Gravity Simulation in Sherlock Holmes style
#include <stdio.h>
#include <math.h>

// Constants
const double G = 6.67408e-11; // Gravitational constant
const double M_EARTH = 5.97237e24; // Mass of Earth
const double R_EARTH = 6.371e6; // Radius of Earth
const double M_SUN = 1.989e30; // Mass of Sun
const double R_SUN = 6.96e8; // Radius of Sun
const double PI = 3.14159; // Pi

// Function to calculate distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1));
}

// Function to calculate gravitational force between two objects
double gravity(double m1, double m2, double r) {
    return G * m1 * m2 / r;
}

// Function to calculate orbital velocity
double orbital_velocity(double m, double r) {
    return sqrt(G * M_SUN / r);
}

// Function to calculate orbital period
double orbital_period(double m, double r) {
    return 2 * PI * sqrt(r * r * r / G);
}

// Function to calculate escape velocity
double escape_velocity(double r) {
    return sqrt(2 * G * M_SUN / r);
}

// Main function
int main() {
    // Calculate distance between Earth and Sun
    double d = distance(0, 0, R_SUN, 0);

    // Calculate gravitational force between Earth and Sun
    double F = gravity(M_EARTH, M_SUN, d);

    // Calculate orbital velocity of Earth
    double v = orbital_velocity(M_EARTH, d);

    // Calculate orbital period of Earth
    double t = orbital_period(M_EARTH, d);

    // Calculate escape velocity of Earth
    double v_esc = escape_velocity(R_EARTH);

    // Print results
    printf("Distance between Earth and Sun: %g\n", d);
    printf("Gravitational force between Earth and Sun: %g\n", F);
    printf("Orbital velocity of Earth: %g\n", v);
    printf("Orbital period of Earth: %g\n", t);
    printf("Escape velocity of Earth: %g\n", v_esc);

    return 0;
}