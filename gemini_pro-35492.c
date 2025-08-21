//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants used in the program
#define NUM_PLANETS 1000000000
#define NUM_STARS 1000000000000
#define NUM_GALAXIES 1000000000000000
#define CHANCE_OF_LIFE 0.1
#define CHANCE_OF_INTELLIGENCE 0.01
#define CHANCE_OF_TECHNOLOGY 0.001
#define CHANCE_OF_WAR 0.0001
#define CHANCE_OF_INVASION 0.00001

// Define the data structures used in the program
typedef struct {
    int num_planets;
    int num_stars;
    int num_galaxies;
    double chance_of_life;
    double chance_of_intelligence;
    double chance_of_technology;
    double chance_of_war;
    double chance_of_invasion;
} parameters;

typedef struct {
    int num_invaded_planets;
    int num_invaded_stars;
    int num_invaded_galaxies;
} results;

// Define the functions used in the program
parameters get_parameters();
results calculate_invasions(parameters parameters);
void print_results(results results);

int main() {
    // Get the parameters from the user
    parameters parameters = get_parameters();

    // Calculate the number of invaded planets, stars, and galaxies
    results results = calculate_invasions(parameters);

    // Print the results
    print_results(results);

    return 0;
}

parameters get_parameters() {
    parameters parameters;

    // Get the number of planets from the user
    printf("Enter the number of planets: ");
    scanf("%d", &parameters.num_planets);

    // Get the number of stars from the user
    printf("Enter the number of stars: ");
    scanf("%d", &parameters.num_stars);

    // Get the number of galaxies from the user
    printf("Enter the number of galaxies: ");
    scanf("%d", &parameters.num_galaxies);

    // Get the chance of life from the user
    printf("Enter the chance of life: ");
    scanf("%lf", &parameters.chance_of_life);

    // Get the chance of intelligence from the user
    printf("Enter the chance of intelligence: ");
    scanf("%lf", &parameters.chance_of_intelligence);

    // Get the chance of technology from the user
    printf("Enter the chance of technology: ");
    scanf("%lf", &parameters.chance_of_technology);

    // Get the chance of war from the user
    printf("Enter the chance of war: ");
    scanf("%lf", &parameters.chance_of_war);

    // Get the chance of invasion from the user
    printf("Enter the chance of invasion: ");
    scanf("%lf", &parameters.chance_of_invasion);

    return parameters;
}

results calculate_invasions(parameters parameters) {
    results results;

    // Calculate the number of invaded planets
    results.num_invaded_planets = parameters.num_planets * parameters.chance_of_life * parameters.chance_of_intelligence * parameters.chance_of_technology * parameters.chance_of_war * parameters.chance_of_invasion;

    // Calculate the number of invaded stars
    results.num_invaded_stars = parameters.num_stars * parameters.chance_of_life * parameters.chance_of_intelligence * parameters.chance_of_technology * parameters.chance_of_war * parameters.chance_of_invasion;

    // Calculate the number of invaded galaxies
    results.num_invaded_galaxies = parameters.num_galaxies * parameters.chance_of_life * parameters.chance_of_intelligence * parameters.chance_of_technology * parameters.chance_of_war * parameters.chance_of_invasion;

    return results;
}

void print_results(results results) {
    // Print the number of invaded planets
    printf("The number of invaded planets is: %d\n", results.num_invaded_planets);

    // Print the number of invaded stars
    printf("The number of invaded stars is: %d\n", results.num_invaded_stars);

    // Print the number of invaded galaxies
    printf("The number of invaded galaxies is: %d\n", results.num_invaded_galaxies);
}