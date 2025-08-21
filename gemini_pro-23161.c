//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: modular
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Define the range of possible values for the input parameters
#define MIN_STAR_COUNT 10
#define MAX_STAR_COUNT 1000
#define MIN_ALIENS_PER_STAR 0
#define MAX_ALIENS_PER_STAR 10
#define MIN_INVASION_PROBABILITY 0.0
#define MAX_INVASION_PROBABILITY 1.0

// Define the data structure to hold the input parameters
typedef struct {
    int star_count;
    int aliens_per_star;
    double invasion_probability;
} input_params;

// Function to calculate the probability of an alien invasion
double calculate_invasion_probability(input_params params) {
    // Check if the input parameters are valid
    if (params.star_count < MIN_STAR_COUNT || params.star_count > MAX_STAR_COUNT) {
        fprintf(stderr, "Error: Invalid star count (%d). Must be between %d and %d.\n", params.star_count, MIN_STAR_COUNT, MAX_STAR_COUNT);
        return -1.0;
    }
    if (params.aliens_per_star < MIN_ALIENS_PER_STAR || params.aliens_per_star > MAX_ALIENS_PER_STAR) {
        fprintf(stderr, "Error: Invalid aliens per star (%d). Must be between %d and %d.\n", params.aliens_per_star, MIN_ALIENS_PER_STAR, MAX_ALIENS_PER_STAR);
        return -1.0;
    }
    if (params.invasion_probability < MIN_INVASION_PROBABILITY || params.invasion_probability > MAX_INVASION_PROBABILITY) {
        fprintf(stderr, "Error: Invalid invasion probability (%f). Must be between %f and %f.\n", params.invasion_probability, MIN_INVASION_PROBABILITY, MAX_INVASION_PROBABILITY);
        return -1.0;
    }

    // Calculate the probability of an alien invasion
    double invasion_probability = 1.0;
    for (int i = 0; i < params.star_count; i++) {
        // Calculate the probability of an alien invasion from this star
        double star_invasion_probability = 1.0 - pow(1.0 - params.invasion_probability, params.aliens_per_star);

        // Multiply the invasion probability by the probability of an invasion from this star
        invasion_probability *= star_invasion_probability;
    }

    return invasion_probability;
}

// Function to print the results of the calculation
void print_results(double invasion_probability) {
    // Check if the invasion probability is valid
    if (invasion_probability < 0.0 || invasion_probability > 1.0) {
        fprintf(stderr, "Error: Invalid invasion probability (%f). Must be between 0.0 and 1.0.\n", invasion_probability);
        return;
    }

    // Print the results of the calculation
    printf("The probability of an alien invasion is %f.\n", invasion_probability);
}

// Main function
int main() {
    // Get the input parameters from the user
    input_params params;
    printf("Enter the number of stars in the galaxy: ");
    scanf("%d", &params.star_count);
    printf("Enter the number of aliens per star: ");
    scanf("%d", &params.aliens_per_star);
    printf("Enter the probability of an alien invasion from each star: ");
    scanf("%lf", &params.invasion_probability);

    // Calculate the probability of an alien invasion
    double invasion_probability = calculate_invasion_probability(params);

    // Print the results of the calculation
    print_results(invasion_probability);

    return 0;
}