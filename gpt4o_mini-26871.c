//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_LIFEFORMS 1000
#define MAX_EVENT_CHANCE 100

typedef struct {
    char name[50];
    int population;
    float technology_level; // Scale from 0.0 to 1.0
} Planet;

typedef struct {
    char species_name[50];
    int population;
    float intelligence_level; // Scale from 0.0 to 1.0
} Lifeform;

float calculate_probability_of_invasion(Planet planet, Lifeform lifeform) {
    float base_invasion_probability = 0.05; // Base invasion probability is 5%
    float tech_factor = planet.technology_level * 0.25; // Tech can increase or decrease probability
    float lifeform_intelligence_factor = lifeform.intelligence_level * 0.25; // Intelligence can also affect

    float invasion_probability = base_invasion_probability + (tech_factor + lifeform_intelligence_factor);
    
    // Ensure probability is between 0 and 1
    if (invasion_probability > 1.0) {
        invasion_probability = 1.0;
    } else if (invasion_probability < 0.0) {
        invasion_probability = 0.0;
    }

    return invasion_probability;
}

void display_planet_info(Planet planet) {
    printf("Planet Name: %s\n", planet.name);
    printf("Population: %d\n", planet.population);
    printf("Technology Level: %.2f\n", planet.technology_level);
}

void display_lifeform_info(Lifeform lifeform) {
    printf("Lifeform Species: %s\n", lifeform.species_name);
    printf("Population: %d\n", lifeform.population);
    printf("Intelligence Level: %.2f\n", lifeform.intelligence_level);
}

void simulate_invasion_event(Planet planet, Lifeform lifeform) {
    float invasion_probability = calculate_probability_of_invasion(planet, lifeform);
    float random_value = ((float) rand() / RAND_MAX); // Random value between 0.0 to 1.0

    printf("\nSimulating invasion event...\n");
    printf("Invasion Probability: %.2f\n", invasion_probability);
    printf("Random Value for Event: %.2f\n", random_value);

    if (random_value < invasion_probability) {
        printf("Invasion successful! The %s species has invaded %s.\n", lifeform.species_name, planet.name);
    } else {
        printf("No invasion occurred. The %s species has retreated.\n", lifeform.species_name);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Planet planets[MAX_PLANETS];
    Lifeform lifeforms[MAX_LIFEFORMS];
    int planet_count = 0;
    int lifeform_count = 0;

    // Sample planets
    Planet earth = {"Earth", 7800000000, 0.7};
    Planet mars = {"Mars", 0, 0.1}; // Assume Mars has no significant technology

    planets[planet_count++] = earth;
    planets[planet_count++] = mars;

    // Sample lifeforms
    Lifeform aliens = {"Aliens", 1000, 0.9}; // Highly intelligent lifeform
    Lifeform monsters = {"Monsters", 500, 0.3}; // Less intelligent lifeform

    lifeforms[lifeform_count++] = aliens;
    lifeforms[lifeform_count++] = monsters;

    // Simulation
    for (int i = 0; i < planet_count; i++) {
        display_planet_info(planets[i]);
        printf("\n");

        for (int j = 0; j < lifeform_count; j++) {
            display_lifeform_info(lifeforms[j]);
            simulate_invasion_event(planets[i], lifeforms[j]);
            printf("\n");
        }
    }

    return 0;
}