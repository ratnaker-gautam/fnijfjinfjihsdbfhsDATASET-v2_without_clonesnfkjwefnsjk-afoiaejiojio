//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 100
#define MAX_LIFE_FORMS 10
#define EARTH_POPULATION 7.8e9
#define AVG_LIFE_EXPECTANCY 72
#define AVG_LIFE_FORMS_PER_PERSON 1
#define AVG_ALIEN_LIFE_EXPECTANCY 200
#define AVG_ALIEN_LIFE_FORMS_PER_PERSON 5
#define MAX_ALIEN_LIFE_FORMS (MAX_LIFE_FORMS * AVG_ALIEN_LIFE_FORMS_PER_PERSON)
#define INVASION_RATE 0.01
#define INVASION_CHANCE (1.0 / (double)MAX_TRIES)
#define INVASION_PROBABILITY (INVASION_RATE * INVASION_CHANCE)
#define EARTH_DESTRUCTION_CHANCE 0.5

// Function to generate a random number between 0 and 1
double rand_double() {
    return rand() / (double)RAND_MAX;
}

int main() {
    srand(time(NULL));
    int tries = 0;
    int invasions = 0;
    double invasion_probability = INVASION_PROBABILITY;
    double earth_destruction_probability = EARTH_DESTRUCTION_CHANCE;

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Calculating the probability of an alien invasion...\n");

    // Simulate alien invasions
    while (tries < MAX_TRIES) {
        if (rand_double() < invasion_probability) {
            invasions++;
        }
        tries++;
    }

    printf("Number of alien invasions: %d\n", invasions);

    // Determine if Earth is destroyed
    if (rand_double() < earth_destruction_probability) {
        printf("Earth is destroyed!\n");
    } else {
        printf("Earth survives!\n");
    }

    return 0;
}