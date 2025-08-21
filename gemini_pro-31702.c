//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants used in the calculation
#define LIGHT_YEARS_PER_PARSEC 3.26
#define STARS_PER_CUBIC_PARSEC 0.0034
#define PLANETS_PER_STAR 1.6
#define INTELLIGENT_CIVILIZATIONS_PER_PLANET 0.000001
#define INVADING_CIVILIZATIONS_PER_INTELLIGENT_CIVILIZATION 0.0000001

// Define the structure to store the input parameters
typedef struct {
    double distance; // Distance to the target system in parsecs
    double search_radius; // Search radius in parsecs
    double observation_time; // Observation time in years
} input_parameters;

// Define the function to calculate the probability of an alien invasion
double calculate_invasion_probability(input_parameters *params) {
    // Calculate the volume of the search space in cubic parsecs
    double search_volume = 4.0 / 3.0 * M_PI * pow(params->search_radius, 3);

    // Calculate the number of stars in the search space
    double num_stars = search_volume * STARS_PER_CUBIC_PARSEC;

    // Calculate the number of planets in the search space
    double num_planets = num_stars * PLANETS_PER_STAR;

    // Calculate the number of intelligent civilizations in the search space
    double num_intelligent_civilizations = num_planets * INTELLIGENT_CIVILIZATIONS_PER_PLANET;

    // Calculate the number of invading civilizations in the search space
    double num_invading_civilizations = num_intelligent_civilizations * INVADING_CIVILIZATIONS_PER_INTELLIGENT_CIVILIZATION;

    // Calculate the probability of an alien invasion
    double invasion_probability = num_invading_civilizations / num_stars * params->observation_time / (LIGHT_YEARS_PER_PARSEC * params->distance);

    return invasion_probability;
}

// Define the main function
int main() {
    // Declare the input parameters
    input_parameters params;

    // Get the input parameters from the user
    printf("Enter the distance to the target system in parsecs: ");
    scanf("%lf", &params.distance);

    printf("Enter the search radius in parsecs: ");
    scanf("%lf", &params.search_radius);

    printf("Enter the observation time in years: ");
    scanf("%lf", &params.observation_time);

    // Calculate the probability of an alien invasion
    double invasion_probability = calculate_invasion_probability(&params);

    // Print the probability of an alien invasion
    printf("The probability of an alien invasion is: %lf\n", invasion_probability);

    return 0;
}