//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: modular
// AlienInvasionProbabilityCalculator.c
// A program to calculate the probability of an alien invasion.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// The following are the input parameters for the calculation.
#define NUM_STARS 1000000000000000000ULL // The number of stars in the Milky Way galaxy.
#define NUM_PLANETS_PER_STAR 10 // The average number of planets per star.
#define PERCENT_PLANETS_WITH_LIFE 10 // The percentage of planets with life.
#define PERCENT_LIFE_FORMS_INTELLIGENT 1 // The percentage of life forms that are intelligent.
#define PERCENT_INTELLIGENT_LIFE_FORMS_HOSTILE 1 // The percentage of intelligent life forms that are hostile.

// The following are the output parameters for the calculation.
#define PROBABILITY_OF_ALIEN_INVASION 0.0 // The probability of an alien invasion.

// The following are the functions used to perform the calculation.
double calculate_probability_of_life(void);
double calculate_probability_of_intelligent_life(void);
double calculate_probability_of_hostile_intelligent_life(void);
double calculate_probability_of_alien_invasion(void);

// The main function.
int main(void) {
    // Calculate the probability of life.
    double probability_of_life = calculate_probability_of_life();

    // Calculate the probability of intelligent life.
    double probability_of_intelligent_life = calculate_probability_of_intelligent_life();

    // Calculate the probability of hostile intelligent life.
    double probability_of_hostile_intelligent_life = calculate_probability_of_hostile_intelligent_life();

    // Calculate the probability of an alien invasion.
    double probability_of_alien_invasion = calculate_probability_of_alien_invasion();

    // Print the results.
    printf("The probability of life is %f.\n", probability_of_life);
    printf("The probability of intelligent life is %f.\n", probability_of_intelligent_life);
    printf("The probability of hostile intelligent life is %f.\n", probability_of_hostile_intelligent_life);
    printf("The probability of an alien invasion is %f.\n", probability_of_alien_invasion);

    return 0;
}

// Calculate the probability of life.
double calculate_probability_of_life(void) {
    return (double)NUM_PLANETS_PER_STAR * (double)PERCENT_PLANETS_WITH_LIFE / 100.0;
}

// Calculate the probability of intelligent life.
double calculate_probability_of_intelligent_life(void) {
    return (double)PERCENT_LIFE_FORMS_INTELLIGENT / 100.0;
}

// Calculate the probability of hostile intelligent life.
double calculate_probability_of_hostile_intelligent_life(void) {
    return (double)PERCENT_INTELLIGENT_LIFE_FORMS_HOSTILE / 100.0;
}

// Calculate the probability of an alien invasion.
double calculate_probability_of_alien_invasion(void) {
    return (double)PROBABILITY_OF_ALIEN_INVASION;
}