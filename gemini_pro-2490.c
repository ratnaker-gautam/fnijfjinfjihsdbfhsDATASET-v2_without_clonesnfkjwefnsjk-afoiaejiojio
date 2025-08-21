//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the probability of an alien invasion
#define P_INVASION 0.00001

// Define the number of years to simulate
#define NUM_YEARS 1000000

// Define the maximum number of aliens that can invade
#define MAX_ALIENS 1000000

// Define the structure of an alien invasion
typedef struct {
    int year;
    int num_aliens;
} Invasion;

// Generate a random number between 0 and 1
double rand01() {
    return (double)rand() / RAND_MAX;
}

// Calculate the probability of an alien invasion in a given year
double p_invasion(int year) {
    return P_INVASION * (1 + (double)year / NUM_YEARS);
}

// Generate a random alien invasion
Invasion generate_invasion() {
    Invasion invasion;
    invasion.year = (int)(rand01() * NUM_YEARS);
    invasion.num_aliens = (int)(rand01() * MAX_ALIENS);
    return invasion;
}

// Simulate an alien invasion
Invasion simulate_invasion() {
    Invasion invasion;
    double p = rand01();
    if (p < p_invasion(invasion.year)) {
        invasion = generate_invasion();
    }
    return invasion;
}

// Print the results of the simulation
void print_results(Invasion invasion) {
    if (invasion.year == 0) {
        printf("No alien invasion occurred.\n");
    } else {
        printf("An alien invasion occurred in year %d with %d aliens.\n", invasion.year, invasion.num_aliens);
    }
}

// Main function
int main() {
    // Set the random seed
    srand(time(NULL));

    // Simulate an alien invasion
    Invasion invasion = simulate_invasion();

    // Print the results of the simulation
    print_results(invasion);

    return 0;
}