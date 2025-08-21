//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the constants
#define MAX_ATTEMPTS 1000
#define MAX_ALIENS 1000
#define EARTH_POPULATION 7000000000
#define ALIEN_TECH_LEVEL 9
#define EARTH_TECH_LEVEL 7
#define PROBABILITY_THRESHOLD 0.5

// Function to calculate the probability of an alien invasion
double calculate_probability(int num_attempts, int num_aliens) {
    double probability = 1.0;
    for (int i = 0; i < num_attempts; i++) {
        probability *= (1.0 - ((double)num_aliens / EARTH_POPULATION));
    }
    return probability;
}

// Function to generate a random number between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print the results
void print_results(double probability) {
    if (probability >= PROBABILITY_THRESHOLD) {
        printf("An alien invasion is imminent! The probability of an invasion is %.2f%%\n", probability * 100);
    } else {
        printf("There is no immediate threat of an alien invasion. The probability of an invasion is %.2f%%\n", probability * 100);
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Get the number of attempts from the user
    int num_attempts = rand_int(1, MAX_ATTEMPTS);

    // Calculate the probability of an alien invasion
    double probability = calculate_probability(num_attempts, MAX_ALIENS);

    // Print the results
    print_results(probability);

    return 0;
}