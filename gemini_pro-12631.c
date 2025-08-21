//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Prototypes
double calculate_probability(double distance, double speed, double population);
double calculate_distance(double speed, double time);
double calculate_population(double birth_rate, double death_rate, double time);

// Main function
int main() {
    // Input variables
    double distance = 0;
    double speed = 0;
    double population = 0;

    // Get input from the user
    printf("Enter the distance to the nearest star system in light years: ");
    scanf("%lf", &distance);
    printf("Enter the speed of the alien spacecraft in light years per year: ");
    scanf("%lf", &speed);
    printf("Enter the population of the alien species: ");
    scanf("%lf", &population);

    // Calculate the probability of an alien invasion
    double probability = calculate_probability(distance, speed, population);

    // Print the result
    printf("The probability of an alien invasion is: %lf%%\n", probability * 100);

    return 0;
}

// Calculate the probability of an alien invasion
double calculate_probability(double distance, double speed, double population) {
    // Calculate the time it would take for the aliens to reach Earth
    double time = calculate_distance(speed, distance);

    // Calculate the population of the aliens at the time of arrival
    double alien_population = calculate_population(population, 0.01, time);

    // Calculate the probability of an invasion
    double probability = alien_population / 1000000000;

    return probability;
}

// Calculate the distance traveled by the aliens
double calculate_distance(double speed, double time) {
    // Distance = Speed * Time
    double distance = speed * time;

    return distance;
}

// Calculate the population of the aliens
double calculate_population(double population, double birth_rate, double time) {
    // Population = Population * e^(Birth Rate * Time)
    double population_growth = exp(birth_rate * time);
    double new_population = population * population_growth;

    return new_population;
}