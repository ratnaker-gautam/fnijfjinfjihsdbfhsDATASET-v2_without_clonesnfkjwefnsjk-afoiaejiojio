//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: innovative
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Define the mass of the Sun (in Earth masses)
#define M_SUN 332946

// Define the mass of the Earth (in Earth masses)
#define M_EARTH 1

// Define the gravitational constant (in AU^3 / (M_SUN * M_EARTH) / day^2)
#define G 0.0002959122082855911

// Define the time step (in days)
#define DT 0.005

// Define the number of planets
#define N_PLANETS 8

// Define the initial positions and velocities of the planets (in AU and AU/day)
double r[N_PLANETS][3] = {
    {0, 0, 0}, // Sun
    {0.3871, 0, 0}, // Mercury
    {0.7233, 0, 0}, // Venus
    {1, 0, 0}, // Earth
    {1.5237, 0, 0}, // Mars
    {5.2042, 0, 0}, // Jupiter
    {9.5826, 0, 0}, // Saturn
    {19.2294, 0, 0} // Uranus
};

double v[N_PLANETS][3] = {
    {0, 0, 0}, // Sun
    {12.44, 0, 0}, // Mercury
    {7.28, 0, 0}, // Venus
    {6.02, 0, 0}, // Earth
    {5.11, 0, 0}, // Mars
    {2.64, 0, 0}, // Jupiter
    {1.96, 0, 0}, // Saturn
    {1.29, 0, 0} // Uranus
};

// Define the masses of the planets (in Earth masses)
double m[N_PLANETS] = {
    M_SUN, // Sun
    0.0553, // Mercury
    0.815, // Venus
    M_EARTH, // Earth
    0.107, // Mars
    317.8, // Jupiter
    95.2, // Saturn
    14.5 // Uranus
};

// Calculate the gravitational force between two planets
void calculate_force(int i, int j) {
    // Calculate the distance between the planets
    double dx = r[i][0] - r[j][0];
    double dy = r[i][1] - r[j][1];
    double dz = r[i][2] - r[j][2];
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double f = G * m[i] * m[j] / r / r;

    // Calculate the direction of the force
    double fx = f * dx / r;
    double fy = f * dy / r;
    double fz = f * dz / r;

    // Add the force to the planets
    v[i][0] -= fx * DT / m[i];
    v[i][1] -= fy * DT / m[i];
    v[i][2] -= fz * DT / m[i];
    v[j][0] += fx * DT / m[j];
    v[j][1] += fy * DT / m[j];
    v[j][2] += fz * DT / m[j];
}

// Update the positions and velocities of the planets
void update_positions() {
    // Update the positions
    for (int i = 0; i < N_PLANETS; i++) {
        r[i][0] += v[i][0] * DT;
        r[i][1] += v[i][1] * DT;
        r[i][2] += v[i][2] * DT;
    }
}

// Print the positions of the planets
void print_positions() {
    for (int i = 0; i < N_PLANETS; i++) {
        printf("%d: (%f, %f, %f)\n", i, r[i][0], r[i][1], r[i][2]);
    }
}

// Main function
int main() {
    // Simulate the Solar System for 1000 days
    for (int i = 0; i < 1000; i++) {
        // Calculate the gravitational forces between all pairs of planets
        for (int j = 0; j < N_PLANETS; j++) {
            for (int k = j + 1; k < N_PLANETS; k++) {
                calculate_force(j, k);
            }
        }

        // Update the positions and velocities of the planets
        update_positions();

        // Print the positions of the planets
        print_positions();
    }

    return 0;
}