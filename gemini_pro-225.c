//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_DAYS 365
#define NUM_HOURS_PER_DAY 24
#define NUM_MINUTES_PER_HOUR 60
#define NUM_SECONDS_PER_MINUTE 60

// Function prototypes
int calculate_alien_invasion_probability(int year);
void print_results(int year, double probability);

int main() {
    // Set the random seed
    srand(time(NULL));

    // Get the current year
    int year = 2023;

    // Calculate the alien invasion probability for the current year
    double probability = calculate_alien_invasion_probability(year);

    // Print the results
    print_results(year, probability);

    return 0;
}

int calculate_alien_invasion_probability(int year) {
    // Calculate the number of seconds in a year
    int num_seconds_in_year = NUM_DAYS * NUM_HOURS_PER_DAY * NUM_MINUTES_PER_HOUR * NUM_SECONDS_PER_MINUTE;

    // Calculate the probability of an alien invasion in a given second
    double probability_per_second = 1.0 / num_seconds_in_year;

    // Calculate the probability of an alien invasion in a given year
    double probability = 1.0 - pow(1.0 - probability_per_second, num_seconds_in_year);

    // Return the probability
    return probability;
}

void print_results(int year, double probability) {
    // Print the year
    printf("Year: %d\n", year);

    // Print the probability
    printf("Probability of alien invasion: %.2f%%\n", probability * 100.0);
}