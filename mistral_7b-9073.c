//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

// Alien invasion probability structure
typedef struct {
    double ufo_sightings_per_year;
    double planet_size;
    double human_population;
    double alien_population;
    double probability;
} alien_invasion_probability;

// Function to calculate the logarithm base 2
double log2(double x) {
    return log(x) / log(2.0);
}

// Function to calculate the alien invasion probability
void calculate_alien_invasion_probability(alien_invasion_probability *aip) {
    aip->probability = log2(aip->alien_population / aip->human_population) * aip->planet_size * aip->ufo_sightings_per_year;
}

int main() {
    // Initializing variables
    alien_invasion_probability earth;
    earth.ufo_sightings_per_year = 12.5;
    earth.planet_size = 12742000.0; // km^2
    earth.human_population = 7500000000.0; // humans
    earth.alien_population = 50000000000.0; // aliens

    // Calculating the probability
    calculate_alien_invasion_probability(&earth);

    printf("The probability of an alien invasion on Earth is: %.2f\n", earth.probability);

    if (earth.probability > 0.1) {
        printf("Warning! High probability of alien invasion! Prepare for battle!\n");
    } else {
        printf("Relax, Earthlings! The probability of an alien invasion is still low.\n");
    }

    // Randomly displaying a happy message or a warning message
    if (rand() % 2) {
        printf("Yippee! A happy little alien just visited us!\n");
    } else {
        printf("Uh oh! The aliens are coming! Run for your lives!\n");
    }

    return 0;
}