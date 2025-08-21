//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants used in the calculation
#define LIGHT_SPEED 299792458 // Speed of light in meters per second
#define AU 149597870700 // Astronomical unit in meters
#define EARTH_RADIUS 6371000 // Earth's radius in meters
#define YEAR 31556926 // Number of seconds in a year
#define PROBABILITY_THRESHOLD 0.01 // Probability threshold for considering an invasion likely

// Define the function to calculate the probability of an alien invasion
double calculate_invasion_probability(int num_stars, double distance_to_nearest_star, double avg_num_planets, double avg_num_intelligent_species, double avg_technological_advancement, double avg_aggression_level) {
    // Calculate the volume of space within which we could detect an alien civilization
    double detection_volume = (4/3) * M_PI * pow(distance_to_nearest_star * num_stars, 3);

    // Calculate the number of potentially habitable planets within the detection volume
    double num_habitable_planets = detection_volume * avg_num_planets;

    // Calculate the number of potentially intelligent species within the detection volume
    double num_intelligent_species = num_habitable_planets * avg_num_intelligent_species;

    // Calculate the number of potentially technologically advanced species within the detection volume
    double num_technologically_advanced_species = num_intelligent_species * avg_technological_advancement;

    // Calculate the number of potentially aggressive species within the detection volume
    double num_aggressive_species = num_technologically_advanced_species * avg_aggression_level;

    // Calculate the probability of an alien invasion
    double invasion_probability = num_aggressive_species / num_stars;

    // Return the invasion probability
    return invasion_probability;
}

// Define the main function
int main() {
    // Get the number of stars in the Milky Way galaxy
    int num_stars;
    printf("Enter the number of stars in the Milky Way galaxy: ");
    scanf("%d", &num_stars);

    // Get the distance to the nearest star
    double distance_to_nearest_star;
    printf("Enter the distance to the nearest star in light years: ");
    scanf("%lf", &distance_to_nearest_star);

    // Get the average number of planets per star
    double avg_num_planets;
    printf("Enter the average number of planets per star: ");
    scanf("%lf", &avg_num_planets);

    // Get the average number of intelligent species per planet
    double avg_num_intelligent_species;
    printf("Enter the average number of intelligent species per planet: ");
    scanf("%lf", &avg_num_intelligent_species);

    // Get the average technological advancement level of intelligent species
    double avg_technological_advancement;
    printf("Enter the average technological advancement level of intelligent species (0-1): ");
    scanf("%lf", &avg_technological_advancement);

    // Get the average aggression level of intelligent species
    double avg_aggression_level;
    printf("Enter the average aggression level of intelligent species (0-1): ");
    scanf("%lf", &avg_aggression_level);

    // Calculate the probability of an alien invasion
    double invasion_probability = calculate_invasion_probability(num_stars, distance_to_nearest_star, avg_num_planets, avg_num_intelligent_species, avg_technological_advancement, avg_aggression_level);

    // Print the invasion probability
    printf("The probability of an alien invasion is: %lf\n", invasion_probability);

    // Check if the invasion probability is above the threshold
    if (invasion_probability > PROBABILITY_THRESHOLD) {
        printf("Warning: The probability of an alien invasion is above the threshold!\n");
    }

    return 0;
}