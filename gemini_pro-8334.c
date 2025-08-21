//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the random number generator
void init_rand() {
    srand(time(NULL));
}

// Generate a random number between 0 and 1
double rand_01() {
    return (double)rand() / (double)RAND_MAX;
}

// Calculate the probability of an alien invasion on a given day
double alien_invasion_probability() {
    // The probability of an alien invasion is very low, so we'll use a small number
    double base_probability = 0.000001;

    // However, the probability can be increased by certain factors, such as:

    // - The number of stars in the galaxy (more stars = more potential aliens)
    double star_factor = 1 + (rand_01() * 1000);

    // - The distance to the nearest star system (closer stars = higher chance of invasion)
    double distance_factor = 1 / (rand_01() * 100 + 1);

    // - The presence of intelligent life on other planets (more intelligent life = more chance of invasion)
    double life_factor = 1 + (rand_01() * 10);

    // Combine all the factors to get the final probability
    double probability = base_probability * star_factor * distance_factor * life_factor;

    return probability;
}

// Print the results
void print_results(double probability) {
    printf("The probability of an alien invasion on this day is: %.10f%%\n", probability * 100);

    if (probability > 0.01) {
        printf("Be careful! Aliens might be coming!");
    } else {
        printf("Relax, aliens are probably not coming today.");
    }
}

int main() {
    // Initialize the random number generator
    init_rand();

    // Calculate the probability of an alien invasion
    double probability = alien_invasion_probability();

    // Print the results
    print_results(probability);

    return 0;
}