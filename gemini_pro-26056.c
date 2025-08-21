//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to hold alien invasion parameters
typedef struct {
    int num_planets;        // Number of planets in the galaxy
    int num_alien_races;    // Number of alien races in the galaxy
    int num_starships;      // Number of starships in the galaxy
    double prob_invasion;    // Probability of an alien invasion
} alien_invasion_params;

// Function to generate random alien invasion parameters
alien_invasion_params generate_random_params() {
    alien_invasion_params params;

    // Set random seed
    srand(time(NULL));

    // Generate random parameters
    params.num_planets = rand() % 1000000 + 1;
    params.num_alien_races = rand() % 1000 + 1;
    params.num_starships = rand() % 10000 + 1;
    params.prob_invasion = (double)rand() / (double)RAND_MAX;

    return params;
}

// Function to calculate the probability of an alien invasion
double calculate_invasion_probability(alien_invasion_params params) {
    // Calculate the probability of an alien invasion
    double prob_invasion = params.prob_invasion * (double)params.num_alien_races / (double)params.num_planets * (double)params.num_starships / (double)params.num_planets;

    return prob_invasion;
}

// Function to print the alien invasion parameters and probability
void print_invasion_params(alien_invasion_params params, double prob_invasion) {
    // Print the alien invasion parameters
    printf("Number of planets: %d\n", params.num_planets);
    printf("Number of alien races: %d\n", params.num_alien_races);
    printf("Number of starships: %d\n", params.num_starships);
    printf("Probability of invasion: %f\n", prob_invasion);
}

// Main function
int main() {
    // Generate random alien invasion parameters
    alien_invasion_params params = generate_random_params();

    // Calculate the probability of an alien invasion
    double prob_invasion = calculate_invasion_probability(params);

    // Print the alien invasion parameters and probability
    print_invasion_params(params, prob_invasion);

    return 0;
}