//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of stars in the Milky Way galaxy
#define NUM_STARS 100000000000ULL

// Define the percentage of stars with planets
#define PERCENT_WITH_PLANETS 0.5

// Define the percentage of planets with life
#define PERCENT_WITH_LIFE 0.01

// Define the percentage of planets with intelligent life
#define PERCENT_WITH_INTELLIGENT_LIFE 0.0001

// Define the percentage of planets with civilizations capable of interstellar travel
#define PERCENT_WITH_CIVILIZATIONS 0.000001

// Define the number of years in a century
#define YEARS_PER_CENTURY 100

// Function to calculate the probability of an alien invasion
double calculate_invasion_probability(void)
{
    // Calculate the number of stars with planets
    unsigned long long num_with_planets = NUM_STARS * PERCENT_WITH_PLANETS;

    // Calculate the number of planets with life
    unsigned long long num_with_life = num_with_planets * PERCENT_WITH_LIFE;

    // Calculate the number of planets with intelligent life
    unsigned long long num_with_intelligent_life = num_with_life * PERCENT_WITH_INTELLIGENT_LIFE;

    // Calculate the number of planets with civilizations capable of interstellar travel
    unsigned long long num_with_civilizations = num_with_intelligent_life * PERCENT_WITH_CIVILIZATIONS;

    // Calculate the number of centuries since the formation of the Milky Way galaxy
    unsigned long long centuries_since_formation = time(NULL) / (YEARS_PER_CENTURY * 365.25 * 24 * 60 * 60);

    // Calculate the probability of an alien invasion
    double invasion_probability = num_with_civilizations * centuries_since_formation / NUM_STARS;

    // Return the invasion probability
    return invasion_probability;
}

// Main function
int main(void)
{
    // Calculate the invasion probability
    double invasion_probability = calculate_invasion_probability();

    // Print the invasion probability
    printf("The probability of an alien invasion is: %.10f\n", invasion_probability);

    // Return 0
    return 0;
}