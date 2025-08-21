//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_TRIALS 10000
#define ALIEN_ATTACK_PROBABILITY 0.0005  // Probability of an alien attack per day

// Function prototypes
double calculate_invasion_probability(int days);
double calculate_expected_invasions(int days);

int main() {
    srand(time(NULL)); // Seed for random number generation

    int days;
    double invasion_probability;

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("This program calculates the probability of an alien invasion over a specified number of days.\n\n");
    
    // User input for number of days
    printf("Enter the number of days to calculate the invasion probability (1-365): ");
    scanf("%d", &days);

    // Input validation
    if (days < 1 || days > 365) {
        printf("Invalid number of days! Please enter a value between 1 and 365.\n");
        return 1;
    }

    // Calculate invasion probability over the specified days
    invasion_probability = calculate_invasion_probability(days);
    printf("The probability of an alien invasion over %d days is approximately %.10f%%.\n", days, invasion_probability * 100);

    // Optional: Display expected number of invasions
    double expected_invasions = calculate_expected_invasions(days);
    printf("The expected number of invasions in %d days is approximately %.4f.\n", days, expected_invasions);
    
    return 0;
}

// Calculate the probability of at least one alien invasion
double calculate_invasion_probability(int days) {
    double probability_no_invasion = pow(1 - ALIEN_ATTACK_PROBABILITY, days);
    return 1 - probability_no_invasion;
}

// Calculate expected number of invasions in the given days
double calculate_expected_invasions(int days) {
    return days * ALIEN_ATTACK_PROBABILITY;
}