//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the constants
#define NUM_ALIENS 100
#define NUM_PLANETS 10
#define NUM_YEARS 100

// Define the struct for the alien
typedef struct {
    int id;
    int planet;
    int year;
} Alien;

// Define the function to generate a random alien
Alien generate_alien() {
    Alien alien;
    alien.id = rand() % NUM_ALIENS;
    alien.planet = rand() % NUM_PLANETS;
    alien.year = rand() % NUM_YEARS;
    return alien;
}

// Define the function to calculate the probability of an alien invasion
double calculate_invasion_probability(Alien aliens[]) {
    double probability = 0.0;
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].planet == 0 && aliens[i].year == 0) {
            probability += 1.0 / NUM_ALIENS;
        }
    }
    return probability;
}

// Define the main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the aliens
    Alien aliens[NUM_ALIENS];
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i] = generate_alien();
    }

    // Calculate the probability of an alien invasion
    double probability = calculate_invasion_probability(aliens);

    // Print the probability
    printf("The probability of an alien invasion is: %f\n", probability);

    return 0;
}