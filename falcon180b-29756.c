//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TRIALS 1000000
#define NUM_ALIENS 100
#define NUM_YEARS 100

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Initialize variables
    int num_invasions = 0;
    int num_years_without_invasion = 0;

    // Simulate the next NUM_YEARS years
    for (int year = 0; year < NUM_YEARS; year++) {
        // Reset variables for each year
        num_invasions = 0;
        num_years_without_invasion = 0;

        // Simulate NUM_TRIALS trials for this year
        for (int trial = 0; trial < NUM_TRIALS; trial++) {
            // Generate a random number between 0 and 1
            double rand_num = rand() / (double)RAND_MAX;

            // If the random number is less than the probability of an invasion,
            // increment the number of invasions for this year
            if (rand_num < 0.001) {
                num_invasions++;
            }

            // If there hasn't been an invasion in the last NUM_TRIALS trials,
            // increment the number of years without an invasion
            if (num_invasions == 0) {
                num_years_without_invasion++;
            }

            // If there has been an invasion in the last NUM_TRIALS trials,
            // reset the number of years without an invasion
            if (num_invasions > 0) {
                num_years_without_invasion = 0;
            }
        }

        // Print the results for this year
        printf("Year %d: %d invasions, longest period without invasion: %d years\n",
               year + 1, num_invasions, num_years_without_invasion);
    }

    return 0;
}