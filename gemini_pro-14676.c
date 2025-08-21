//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of years to simulate
#define NUM_YEARS 1000

// Define the probability of an alien invasion in any given year
#define PROB_INVASION 0.001

// Define the probability of an alien invasion in any given year, given that there was an invasion in the previous year
#define PROB_INVASION_GIVEN_PREVIOUS 0.1

// Declare the function to calculate the probability of an alien invasion in a given year
double calculate_invasion_probability(int year, int previous_invasion);

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Declare the variables to store the number of invasions and the total number of years simulated
    int num_invasions = 0;
    int total_years = 0;

    // Simulate the alien invasion for NUM_YEARS years
    for (int i = 0; i < NUM_YEARS; i++) {
        // Calculate the probability of an alien invasion in the current year
        double invasion_probability = calculate_invasion_probability(i, num_invasions > 0);

        // Generate a random number between 0 and 1
        double random_number = (double)rand() / (double)RAND_MAX;

        // If the random number is less than the invasion probability, then an invasion occurs
        if (random_number < invasion_probability) {
            num_invasions++;
        }

        // Increment the total number of years simulated
        total_years++;
    }

    // Calculate the average number of invasions per year
    double average_invasions_per_year = (double)num_invasions / (double)total_years;

    // Print the results
    printf("Number of invasions: %d\n", num_invasions);
    printf("Total years simulated: %d\n", total_years);
    printf("Average number of invasions per year: %f\n", average_invasions_per_year);

    return 0;
}

// Function to calculate the probability of an alien invasion in a given year
double calculate_invasion_probability(int year, int previous_invasion) {
    // If this is the first year, then the probability of an invasion is just the base probability
    if (year == 0) {
        return PROB_INVASION;
    } else if(previous_invasion) // If there was an invasion in the previous year, then the probability of an invasion is increased
    {
        return PROB_INVASION_GIVEN_PREVIOUS;
    }  
    // Otherwise, the probability of an invasion is the same as the base probability
    else {
        return PROB_INVASION;
    }
}