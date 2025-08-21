//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define TOTAL_CITIES 100
#define MAX_DISTANCE 500 // in kilometers
#define MAX_ARMY_SIZE 5000
#define MAX_EQUIPMENT 10000

typedef struct {
    char name[50];
    int population;
    int army_size;
    int equipment_available;
    int distance_from_base; // in kilometers
} City;

typedef struct {
    City cities[TOTAL_CITIES];
    int city_count;
} Planet;

void initialize_planet(Planet *planet) {
    strcpy(planet->cities[0].name, "New York");
    planet->cities[0].population = 8000000;
    planet->cities[0].army_size = rand() % MAX_ARMY_SIZE + 1;
    planet->cities[0].equipment_available = rand() % MAX_EQUIPMENT + 1;
    planet->cities[0].distance_from_base = rand() % MAX_DISTANCE;

    // We'll fill other cities with a loop
    for (int i = 1; i < TOTAL_CITIES; i++) {
        sprintf(planet->cities[i].name, "City_%d", i);
        planet->cities[i].population = rand() % 1000000 + 50000;
        planet->cities[i].army_size = rand() % MAX_ARMY_SIZE + 1;
        planet->cities[i].equipment_available = rand() % MAX_EQUIPMENT + 1;
        planet->cities[i].distance_from_base = rand() % MAX_DISTANCE;
    }
    planet->city_count = TOTAL_CITIES;
}

double calculate_invasion_probability(City city) {
    double probability = 0.0;

    // A simple formula for probability based on population, army size, and distance
    probability += (city.population / 10000.0) * 0.5; // Higher population increases chances
    probability += (city.army_size / 1000.0) * 1.0; // More army size increases resistance
    probability -= (city.distance_from_base / 100.0) * 0.5; // Further the city, lesser the chance

    // Ensure probability is clamped between 0 and 100
    if (probability < 0) {
        probability = 0;
    } else if (probability > 100) {
        probability = 100;
    }
    return probability;
}

void display_invasion_probabilities(Planet planet) {
    printf("\n--- Alien Invasion Probability Report ---\n");
    for (int i = 0; i < planet.city_count; i++) {
        double invasion_probability = calculate_invasion_probability(planet.cities[i]);
        printf("City: %s\n", planet.cities[i].name);
        printf("Population: %d\n", planet.cities[i].population);
        printf("Army Size: %d\n", planet.cities[i].army_size);
        printf("Equipment Available: %d\n", planet.cities[i].equipment_available);
        printf("Distance from Base: %d km\n", planet.cities[i].distance_from_base);
        printf("Invasion Probability: %.2f%%\n", invasion_probability);
        printf("-----------------------------------------\n");
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    Planet planet;
    
    initialize_planet(&planet);
    display_invasion_probabilities(planet);
    
    return 0;
}