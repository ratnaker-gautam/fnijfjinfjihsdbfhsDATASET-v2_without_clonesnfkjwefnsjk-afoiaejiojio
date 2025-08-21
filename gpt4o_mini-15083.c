//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 50

// Function to calculate the probability of alien invasion based on various factors
double calculate_invasion_probability(int population, int technology_level, int resource_availability, int defense_strength) {
    // Basic algorithm to compute probability based on arbitrary constants
    return (population * 0.3 + technology_level * 0.5 + resource_availability * 0.1 - defense_strength * 0.2) / 100.0;
}

// Function to generate a random number in range
int random_in_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Structure to hold data for each planet
typedef struct {
    char name[20];
    int population;
    int technology_level;
    int resource_availability;
    int defense_strength;
    double invasion_probability;
} Planet;

// Function to create a planet with random attributes
void create_planet(Planet *planet) {
    snprintf(planet->name, sizeof(planet->name), "Planet-%d", random_in_range(1, 100));
    planet->population = random_in_range(1e5, 1e7);
    planet->technology_level = random_in_range(1, 10);
    planet->resource_availability = random_in_range(1, 10);
    planet->defense_strength = random_in_range(1, 10);
    planet->invasion_probability = calculate_invasion_probability(
        planet->population, planet->technology_level, planet->resource_availability, planet->defense_strength);
}

// Function to print planet details
void print_planet_details(Planet planet) {
    printf("--------------------------------------------------\n");
    printf("Name: %s\n", planet.name);
    printf("Population: %d\n", planet.population);
    printf("Technology Level: %d\n", planet.technology_level);
    printf("Resource Availability: %d\n", planet.resource_availability);
    printf("Defense Strength: %d\n", planet.defense_strength);
    printf("Invasion Probability: %.2f%%\n", planet.invasion_probability * 100);
    printf("--------------------------------------------------\n");
}

// Main function
int main() {
    srand(time(0)); // Seed random number generator

    Planet planets[MAX_PLANETS];
    
    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Simulating data for a maximum of %d planets...\n", MAX_PLANETS);
    printf("Generating planets...\n");

    // Create multiple planets and calculate their invasion probabilities
    for (int i = 0; i < MAX_PLANETS; i++) {
        create_planet(&planets[i]);
    }

    // Display details for all created planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        print_planet_details(planets[i]);
    }

    // Determine average invasion probability
    double total_probability = 0.0;
    for (int i = 0; i < MAX_PLANETS; i++) {
        total_probability += planets[i].invasion_probability;
    }
    double average_probability = total_probability / MAX_PLANETS;
    printf("Average Invasion Probability for all planets: %.2f%%\n", average_probability * 100);

    printf("Thank you for using the Alien Invasion Probability Calculator!\n");
    return 0;
}