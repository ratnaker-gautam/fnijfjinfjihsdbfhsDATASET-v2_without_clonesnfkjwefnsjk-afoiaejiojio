//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_POPULATION 1000000
#define MAX_TECH_LEVEL 100
#define MAX_SHIELD_STRENGTH 100
#define EVENT_COUNT 5

typedef struct {
    char name[50];
    long population;
    int tech_level;
    int shield_strength;
    int alien_hostility;
} Planet;

void initialize_planet(Planet *planet, const char *name) {
    snprintf(planet->name, sizeof(planet->name), "%s", name);
    planet->population = rand() % MAX_POPULATION + 1; // Population between 1 and MAX_POPULATION
    planet->tech_level = rand() % MAX_TECH_LEVEL + 1; // Tech level between 1 and MAX_TECH_LEVEL
    planet->shield_strength = rand() % MAX_SHIELD_STRENGTH + 1; // Shield strength between 1 and MAX_SHIELD_STRENGTH
    planet->alien_hostility = rand() % 101; // Alien hostility between 0 and 100
}

double calculate_invasion_probability(Planet planet) {
    double invasion_probability = 0.0;

    // Simple formula based on population, tech level, shield strength, and alien hostility
    invasion_probability += (double)planet.population / MAX_POPULATION * 0.4;
    invasion_probability += (double)planet.tech_level / MAX_TECH_LEVEL * 0.2;
    invasion_probability -= (double)planet.shield_strength / MAX_SHIELD_STRENGTH * 0.3;
    invasion_probability += (double)planet.alien_hostility / 100 * 0.4;

    // Clamp the result to a range [0, 1]
    if (invasion_probability < 0) {
        invasion_probability = 0;
    } else if (invasion_probability > 1) {
        invasion_probability = 1;
    }

    return invasion_probability * 100; // Return percentage
}

void display_invasion_probabilities(Planet planets[], int count) {
    printf("\nInvasion Probabilities:\n");
    printf("------------------------------------------\n");
    printf("%-20s %-12s %-11s %-15s %-14s %-18s\n", "Planet Name", "Population", "Tech Level", "Shield Strength", "Alien Hostility", "Invasion Probability (%)");
    printf("------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        double probability = calculate_invasion_probability(planets[i]);
        printf("%-20s %-12ld %-11d %-15d %-14d %-18.2f\n",
               planets[i].name, planets[i].population, planets[i].tech_level,
               planets[i].shield_strength, planets[i].alien_hostility, probability);
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Planet planets[MAX_PLANETS];
    
    // Sample names of planets
    const char *planet_names[EVENT_COUNT] = {
        "Gorath",
        "Zephyran",
        "Lunaris",
        "Vortexia",
        "Xenor"
    };
    
    // Initialize planets
    for (int i = 0; i < EVENT_COUNT; i++) {
        initialize_planet(&planets[i], planet_names[i]);
    }

    // Display the invasion probabilities
    display_invasion_probabilities(planets, EVENT_COUNT);

    return 0;
}