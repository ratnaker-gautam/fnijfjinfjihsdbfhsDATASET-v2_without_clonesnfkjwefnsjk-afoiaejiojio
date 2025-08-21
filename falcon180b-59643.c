//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DIMENSION 10
#define MAX_DISTANCE 100
#define MAX_POPULATION 1000
#define PROBABILITY_OF_INVASION 0.1

// define the structure of a planet
typedef struct {
    int dimension; // the dimension of the planet
    double distance; // the distance from the center of the universe
    int population; // the population of the planet
} Planet;

// define the structure of a universe
typedef struct {
    Planet planets[MAX_DIMENSION]; // an array of planets
} Universe;

// define the function to initialize a planet
void initialize_planet(Planet* planet, int dimension, double distance, int population) {
    planet->dimension = dimension;
    planet->distance = distance;
    planet->population = population;
}

// define the function to initialize a universe
void initialize_universe(Universe* universe) {
    for (int i = 0; i < MAX_DIMENSION; i++) {
        Planet planet;
        initialize_planet(&planet, i, (double)i * 10.0, rand() % MAX_POPULATION + 1);
        universe->planets[i] = planet;
    }
}

// define the function to calculate the probability of an alien invasion
double calculate_probability_of_invasion(Universe* universe) {
    double probability = 0.0;
    for (int i = 0; i < MAX_DIMENSION; i++) {
        if (universe->planets[i].population > 0) {
            probability += (double)universe->planets[i].population / MAX_POPULATION * PROBABILITY_OF_INVASION;
        }
    }
    return probability;
}

// define the function to print the universe
void print_universe(Universe* universe) {
    for (int i = 0; i < MAX_DIMENSION; i++) {
        printf("Dimension %d, Distance %.2f, Population %d\n", universe->planets[i].dimension, universe->planets[i].distance, universe->planets[i].population);
    }
}

// define the main function
int main() {
    Universe universe;
    initialize_universe(&universe);
    srand(time(NULL)); // seed the random number generator
    double probability_of_invasion = calculate_probability_of_invasion(&universe);
    printf("The probability of an alien invasion is %.2f%%\n", probability_of_invasion * 100.0);
    print_universe(&universe);
    return 0;
}