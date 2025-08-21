//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of years to simulate
#define YEARS 100

// Define the probability of an alien invasion in any given year
#define PROBABILITY 0.0001

// Define the maximum number of alien invasions that can occur in a single year
#define MAX_INVASIONS 10

// Function to generate a random number between 0 and 1
double rand01() {
    return (double)rand() / (double)RAND_MAX;
}

// Function to simulate an alien invasion
int simulate_invasion() {
    // Generate a random number to determine if an invasion will occur
    double r = rand01();
    if (r < PROBABILITY) {
        // An invasion will occur
        return 1;
    } else {
        // No invasion will occur
        return 0;
    }
}

// Function to simulate a year
int simulate_year() {
    // Initialize the number of invasions to 0
    int invasions = 0;

    // Loop through each day of the year
    for (int i = 0; i < 365; i++) {
        // Simulate an invasion
        if (simulate_invasion()) {
            // An invasion occurred
            invasions++;
        }
    }

    // Return the number of invasions that occurred
    return invasions;
}

// Function to simulate multiple years
int simulate_years() {
    // Initialize the total number of invasions to 0
    int total_invasions = 0;

    // Loop through each year
    for (int i = 0; i < YEARS; i++) {
        // Simulate a year
        int invasions = simulate_year();

        // Add the number of invasions to the total
        total_invasions += invasions;
    }

    // Return the total number of invasions
    return total_invasions;
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Simulate multiple years
    int total_invasions = simulate_years();

    // Print the total number of invasions
    printf("Total number of invasions: %d\n", total_invasions);

    return 0;
}