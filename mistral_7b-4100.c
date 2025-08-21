//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define some constants
#define NUM_PLANETS 10
#define ALIEN_SPEED_FACTOR 2.5
#define MIN_ALIEN_PROBABILITY 0.1
#define MAX_ALIEN_PROBABILITY 0.9

// Define a struct for a planet
typedef struct {
    char name[20];
    double current_population;
    double max_population;
    double alien_probability;
} Planet;

// Function to generate a random number between min and max
double rand_double(double min, double max) {
    return min + (rand() / (RAND_MAX / (max - min)));
}

// Function to calculate the alien invasion probability for a planet
double calculate_alien_probability(Planet *planet) {
    // Calculate the growth rate based on current population and maximum population
    double growth_rate = log(planet->max_population / planet->current_population) / log(1 + 0.01);

    // Calculate the alien probability based on growth rate
    double alien_probability = MIN_ALIEN_PROBABILITY + (MAX_ALIEN_PROBABILITY - MIN_ALIEN_PROBABILITY) * pow(growth_rate, ALIEN_SPEED_FACTOR);

    return alien_probability;
}

// Function to print the details of a planet
void print_planet(Planet *planet) {
    printf("%s: Current Population = %.2f, Max Population = %.2f, Alien Probability = %.4f\n", planet->name, planet->current_population, planet->max_population, planet->alien_probability);
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of Planet structures
    Planet planets[NUM_PLANETS];

    // Initialize the planets with random names, populations and maximum populations
    for (int i = 0; i < NUM_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i + 1);
        planets[i].current_population = rand_double(10000, 50000);
        planets[i].max_population = rand_double(50000, 100000);
        planets[i].alien_probability = 0.0;
    }

    // Calculate the alien probability for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].alien_probability = calculate_alien_probability(&planets[i]);
    }

    // Print the details of each planet
    printf("\nAlien Invasion Probability Calculator Results:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        print_planet(&planets[i]);
    }

    return 0;
}