//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PLANETS 100
#define MAX_ALIENS 1000
#define DISTANCE_THRESHOLD 5000 // Distance at which aliens might not invade
#define BASE_PROBABILITY 0.1     // Base probability of invasion

typedef struct {
    char name[50];
    float distance; // Distance from Earth in light years
    int alien_population; // Number of aliens
    float intelligence_level; // Average intelligence level on a scale of 0-10
} Planet;

void initialize_planet(Planet *planet, const char *name, float distance, int population, float intelligence) {
    strcpy(planet->name, name);
    planet->distance = distance;
    planet->alien_population = population;
    planet->intelligence_level = intelligence;
}

float calculate_invasion_probability(Planet planet) {
    if (planet.distance > DISTANCE_THRESHOLD) {
        return 0.0f; // Too far
    }
    
    float invasion_chance = BASE_PROBABILITY;
    invasion_chance += (float)planet.alien_population / MAX_ALIENS * 0.5;
    invasion_chance += planet.intelligence_level / 10.0 * 0.5;

    if (invasion_chance > 1.0) {
        invasion_chance = 1.0; // Probability cannot exceed 1
    }
    
    return invasion_chance;
}

void display_invitation_status(Planet planet) {
    float probability = calculate_invasion_probability(planet);
    
    printf("Planet: %s\n", planet.name);
    printf("Distance from Earth: %.2f light years\n", planet.distance);
    printf("Alien Population: %d\n", planet.alien_population);
    printf("Average Intelligence Level: %.2f\n", planet.intelligence_level);
    printf("Invasion Probability: %.2f%%\n\n", probability * 100);
    
    if (probability > 0.5) {
        printf("Alert! High probability of invasion from %s!\n", planet.name);
    } else {
        printf("All is calm from the direction of %s.\n", planet.name);
    }
}

int main() {
    srand((unsigned int)time(NULL)); // Seed for random generations

    Planet planets[MAX_PLANETS];
    int planet_count = 10; // We will generate 10 sample planets

    initialize_planet(&planets[0], "Xenon Prime", 4500, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);
    initialize_planet(&planets[1], "Zeta Reticulon", 3000, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);
    initialize_planet(&planets[2], "Alpha Centauri", 4.37, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);
    initialize_planet(&planets[3], "Borgon 12", 320, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);
    initialize_planet(&planets[4], "Talos 27", 4850, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);
    initialize_planet(&planets[5], "Tridon", 1500, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);
    initialize_planet(&planets[6], "Cygnus X1", 1000, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);
    initialize_planet(&planets[7], "Sirius B", 8.6, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);
    initialize_planet(&planets[8], "Andromeda", 2.537, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);
    initialize_planet(&planets[9], "M51 Whirlpool", 23, rand() % MAX_ALIENS, ((float)(rand() % 100)) / 10);

    printf("Alien Invasion Probability Calculation:\n");
    printf("---------------------------------------------------------\n");

    for (int i = 0; i < planet_count; i++) {
        display_invitation_status(planets[i]);
    }

    return 0;
}