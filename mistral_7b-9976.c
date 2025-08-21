//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate random number between min and max
int rand_num(int min, int max) {
    int range = max - min + 1;
    int result = rand() % range;
    return result + min;
}

// Function to calculate alien invasion probability
double calc_invasion_prob(int ufo_sightings, int population) {
    double probability = (double) ufo_sightings / population;
    return probability;
}

int main() {
    srand(time(NULL)); // Initialize random number generator

    int num_nights = 30; // Number of nights
    int population = 1000000; // Total population
    int ufo_sightings = 0; // Number of UFO sightings

    printf("\n***** ALIEN INVASION PROBABILITY CALCULATOR *****\n");
    printf("\nNights: %d\n", num_nights);
    printf("\nPopulation: %d\n", population);
    printf("\n----------------------------------------------\n");

    for (int i = 1; i <= num_nights; i++) {
        int sighting = rand_num(0, 1); // Generate random number (0 or 1) for UFO sighting

        if (sighting == 1) {
            ufo_sightings++; // Increment sightings count if UFO is sighted
            printf("\nUFO sighted on night %d!\n", i);
        }

        printf("\nNight %d: %s\n", i, sighting == 1 ? "UFO sighting reported" : "No UFO sighting reported");
        printf("\n----------------------------------------------\n");
    }

    double invasion_prob = calc_invasion_prob(ufo_sightings, population); // Calculate invasion probability

    printf("\n----------------------------------------------\n");
    printf("\nTotal UFO sightings: %d\n", ufo_sightings);
    printf("\nAlien invasion probability: %.2f%%\n", invasion_prob * 100);

    if (invasion_prob > 0.05) { // If invasion probability is greater than 5%
        printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
        printf("\nALIEN INVASION PROBABILITY IS HIGH (%0.2f%%)!!!!! DROP EVERYTHING AND PREPARE FOR DEFENSE!!!", invasion_prob * 100);
        printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    }

    return 0;
}