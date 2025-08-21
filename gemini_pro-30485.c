//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants used in the calculation
#define EARTH_AGE 4.54e9 // Age of the Earth in years
#define MILKY_WAY_AGE 1.3e10 // Age of the Milky Way in years
#define UNIVERSE_AGE 1.38e10 // Age of the Universe in years
#define LIGHT_YEARS_PER_HOUR 670616629 // Speed of light in kilometers per hour
#define EARTH_RADIUS 6371 // Radius of the Earth in kilometers
#define PROBABILITY_OF_INTELLIGENT_LIFE 0.01 // Probability that a star system has intelligent life

// Calculate the number of stars in the Milky Way
double num_stars_milky_way() {
    return 100e9; // Estimated number of stars in the Milky Way
}

// Calculate the number of stars in the Universe
double num_stars_universe() {
    return 100e12; // Estimated number of stars in the Universe
}

// Calculate the number of habitable zones in the Milky Way
double num_habitable_zones_milky_way() {
    return 0.1 * num_stars_milky_way(); // Estimated number of habitable zones in the Milky Way
}

// Calculate the number of habitable zones in the Universe
double num_habitable_zones_universe() {
    return 0.1 * num_stars_universe(); // Estimated number of habitable zones in the Universe
}

// Calculate the probability that a star system has intelligent life
double probability_intelligent_life() {
    return PROBABILITY_OF_INTELLIGENT_LIFE;
}

// Calculate the number of star systems with intelligent life in the Milky Way
double num_intelligent_life_milky_way() {
    return probability_intelligent_life() * num_habitable_zones_milky_way();
}

// Calculate the number of star systems with intelligent life in the Universe
double num_intelligent_life_universe() {
    return probability_intelligent_life() * num_habitable_zones_universe();
}

// Calculate the average distance between star systems with intelligent life in the Milky Way
double avg_distance_intelligent_life_milky_way() {
    return sqrt(num_stars_milky_way() / num_intelligent_life_milky_way());
}

// Calculate the average distance between star systems with intelligent life in the Universe
double avg_distance_intelligent_life_universe() {
    return sqrt(num_stars_universe() / num_intelligent_life_universe());
}

// Calculate the probability that an alien civilization is within communication range of Earth
double probability_communication_range() {
    return (2 * EARTH_RADIUS) / (4 * M_PI * pow(avg_distance_intelligent_life_milky_way(), 3));
}

// Calculate the probability that an alien civilization has visited Earth
double probability_visited_earth() {
    return probability_intelligent_life() * exp(-EARTH_AGE / (1000 * avg_distance_intelligent_life_milky_way() / LIGHT_YEARS_PER_HOUR));
}

// Main function
int main() {
    // Calculate the probability of alien invasion based on the Fermi paradox
    double probability_invasion = probability_intelligent_life() * probability_communication_range() * probability_visited_earth();

    // Print the results
    printf("Number of stars in the Milky Way: %e\n", num_stars_milky_way());
    printf("Number of stars in the Universe: %e\n", num_stars_universe());
    printf("Number of habitable zones in the Milky Way: %e\n", num_habitable_zones_milky_way());
    printf("Number of habitable zones in the Universe: %e\n", num_habitable_zones_universe());
    printf("Probability of intelligent life per star system: %f\n", probability_intelligent_life());
    printf("Number of star systems with intelligent life in the Milky Way: %e\n", num_intelligent_life_milky_way());
    printf("Number of star systems with intelligent life in the Universe: %e\n", num_intelligent_life_universe());
    printf("Average distance between intelligent life in the Milky Way (light years): %f\n", avg_distance_intelligent_life_milky_way());
    printf("Average distance between intelligent life in the Universe (light years): %f\n", avg_distance_intelligent_life_universe());
    printf("Probability of communication range with alien civilization: %f\n", probability_communication_range());
    printf("Probability of alien civilization visiting Earth: %f\n", probability_visited_earth());
    printf("Probability of alien invasion: %f\n", probability_invasion);

    return 0;
}