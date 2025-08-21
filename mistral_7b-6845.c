//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

// Function to calculate the probability of alien invasion based on various factors
double calculate_alien_invasion_probability(int num_satellites, int num_ufo_sightings, double earth_size, double alien_technology_level) {
    double probability = 0.0;

    // Constants for base probabilities
    double base_probability_satellites = 0.02;
    double base_probability_ufo_sightings = 0.05;
    double base_probability_earth_size = 0.01;
    double base_probability_alien_technology = 0.1;

    // Adjust probabilities based on given factors
    probability += base_probability_satellites * (double) num_satellites / pow(10, 6);
    probability += base_probability_ufo_sightings * (double) num_ufo_sightings / 1000;
    probability += base_probability_earth_size * log(earth_size);
    probability += base_probability_alien_technology * pow(10, alien_technology_level);

    // Limit probability to between 0 and 1
    probability = fmin(1.0, probability);

    return probability;
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Enter the number of satellites in orbit around Earth: ");
    int num_satellites;
    scanf("%d", &num_satellites);

    printf("Enter the number of UFO sightings this year: ");
    int num_ufo_sightings;
    scanf("%d", &num_ufo_sightings);

    printf("Enter the size of Earth (in kilometers): ");
    double earth_size;
    scanf("%lf", &earth_size);

    printf("Enter the alien technology level (on a scale from 1 to 10): ");
    double alien_technology_level;
    scanf("%lf", &alien_technology_level);

    double probability = calculate_alien_invasion_probability(num_satellites, num_ufo_sightings, earth_size, alien_technology_level);

    printf("The probability of an alien invasion is %.2f!\n", probability);

    if (probability > 0.5) {
        printf("RUN FOR YOUR LIFE! THE ALIENS ARE COMING!\n");
    } else {
        printf("Relax, the probability of an alien invasion is still low.\n");
    }

    return 0;
}