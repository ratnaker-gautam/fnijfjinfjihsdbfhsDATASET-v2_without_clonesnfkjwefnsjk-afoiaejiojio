//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Initialize constants
#define AU 1.496e11 // Astronomical Unit (km)
#define LY 9.461e12 // Light Year (km)
#define Msun 1.989e30 // Solar Mass (kg)
#define G 6.674e-11 // Gravitational Constant (N m^2 kg^-2)

// Function to calculate gravitational force between two celestial bodies
double gravitational_force(double m1, double m2, double r) {
    return (G * m1 * m2) / (r * r);
}

// Function to calculate orbital period of a planet
double orbital_period(double m_star, double m_planet, double a) {
    return sqrt((4 * M_PI * M_PI * a * a * a) / (G * (m_star + m_planet))) / (3600 * 24 * 365.25); // orbital period in Earth years
}

// Function to calculate the probability of an alien invasion based on Drake's equation
double alien_invasion_probability(double n, double f_p, double n_e, double f_l, double f_i, double f_c, double l) {
    return n * f_p * n_e * f_l * f_i * f_c * l;
}

// Main function
int main() {

    // Initialize variables
    double m_sun = 1.989e30; // Solar Mass (kg)
    double m_earth = 5.972e24; // Earth Mass (kg)
    double a_earth = 1.496e11; // Earth's Semi-Major Axis (km)
    double T_earth = 365.25; // Earth's orbital period (days)
    double n = 1000000000000; // Number of stars in the Milky Way
    double f_p = 0.1; // Fraction of stars with planets
    double n_e = 10; // Average number of planets per star
    double f_l = 0.01; // Fraction of planets in the habitable zone
    double f_i = 0.001; // Fraction of habitable planets with intelligent life
    double f_c = 0.0001; // Fraction of intelligent civilizations with the technology to invade Earth
    double l = 100000; // Characteristic lifetime of an intelligent civilization (years)

    // Calculate gravitational force between the Sun and Earth
    double F_grav = gravitational_force(m_sun, m_earth, a_earth);

    // Calculate Earth's orbital period
    double T = orbital_period(m_sun, m_earth, a_earth);

    // Calculate the probability of an alien invasion
    double p = alien_invasion_probability(n, f_p, n_e, f_l, f_i, f_c, l);

    // Print the results
    printf("Gravitational force between the Sun and Earth: %.2e N\n", F_grav);
    printf("Earth's orbital period: %.2f days\n", T);
    printf("Probability of an alien invasion: %.2e\n", p);

    return 0;
}