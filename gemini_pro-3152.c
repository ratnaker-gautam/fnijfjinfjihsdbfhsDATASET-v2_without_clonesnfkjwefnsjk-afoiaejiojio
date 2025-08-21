//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define EARTH_RADIUS 6371000 // in meters
#define SPEED_OF_LIGHT 299792458 // in meters per second
#define PROBABILITY_OF_ALIEN_INHABITED_PLANET 0.0000001
#define PROBABILITY_OF_ALIENS_VISITING_EARTH 0.00000001

// Function prototypes
double calculate_probability_of_alien_invasion(double distance_to_nearest_star, double star_age);
void print_probability_of_alien_invasion(double probability);

int main() {
    // Get the distance to the nearest star from the user
    printf("Enter the distance to the nearest star in light years: ");
    double distance_to_nearest_star;
    scanf("%lf", &distance_to_nearest_star);

    // Get the age of the star from the user
    printf("Enter the age of the star in billions of years: ");
    double star_age;
    scanf("%lf", &star_age);

    // Calculate the probability of alien invasion
    double probability_of_alien_invasion = calculate_probability_of_alien_invasion(distance_to_nearest_star, star_age);

    // Print the probability of alien invasion
    print_probability_of_alien_invasion(probability_of_alien_invasion);

    return 0;
}

double calculate_probability_of_alien_invasion(double distance_to_nearest_star, double star_age) {
    // Convert the distance to the nearest star from light years to meters
    double distance_to_nearest_star_in_meters = distance_to_nearest_star * SPEED_OF_LIGHT * 365 * 24 * 60 * 60;

    // Calculate the probability of an alien-inhabited planet around the nearest star
    double probability_of_alien_inhabited_planet = PROBABILITY_OF_ALIEN_INHABITED_PLANET;

    // Calculate the probability of aliens visiting Earth
    double probability_of_aliens_visiting_earth = PROBABILITY_OF_ALIENS_VISITING_EARTH;

    // Calculate the probability of alien invasion
    double probability_of_alien_invasion = probability_of_alien_inhabited_planet * probability_of_aliens_visiting_earth * exp(-distance_to_nearest_star_in_meters / (SPEED_OF_LIGHT * star_age));

    return probability_of_alien_invasion;
}

void print_probability_of_alien_invasion(double probability) {
    printf("The probability of alien invasion is: %.10f\n", probability);
}