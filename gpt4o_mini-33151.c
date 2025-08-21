//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PLANETS 100
#define MAX_BREEDS 10

typedef struct {
    char name[50];
    int distance; // in light years
    double probability_of_invasion; // From 0.0 to 1.0
    int breed_count;
    char invasions[MAX_BREEDS][50];
} Planet;

void initialize_planet(Planet *planet, const char *name, int distance) {
    strncpy(planet->name, name, sizeof(planet->name) - 1);
    planet->distance = distance;
    planet->probability_of_invasion = (double)rand() / RAND_MAX; // Probability between 0 and 1
    planet->breed_count = rand() % (MAX_BREEDS + 1); // Up to MAX_BREEDS types of aliens
    for (int i = 0; i < planet->breed_count; i++) {
        snprintf(planet->invasions[i], sizeof(planet->invasions[i]), "Alien Breed %d", i + 1);
    }
}

void display_planet_info(const Planet *planet) {
    printf("Planet Name: %s\n", planet->name);
    printf("Distance from Earth: %d light years\n", planet->distance);
    printf("Probability of Invasion: %.2f%%\n", planet->probability_of_invasion * 100);
    printf("Types of Alien Breeds:\n");
    for (int i = 0; i < planet->breed_count; i++) {
        printf(" - %s\n", planet->invasions[i]);
    }
    printf("\n");
}

double calculate_average_invasion_probability(Planet planets[], int planet_count) {
    double total_probability = 0.0;
    for (int i = 0; i < planet_count; i++) {
        total_probability += planets[i].probability_of_invasion;
    }
    return total_probability / planet_count;
}

void list_aliens_above_threshold(Planet planets[], int planet_count, double threshold) {
    printf("Planets with Invasion Probability above %.2f%%:\n", threshold * 100);
    for (int i = 0; i < planet_count; i++) {
        if (planets[i].probability_of_invasion > threshold) {
            printf(" - %s (Probability: %.2f%%)\n", planets[i].name, planets[i].probability_of_invasion * 100);
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Planet planets[MAX_PLANETS];
    int planet_count = 0;

    // Initialize a sample of planets
    initialize_planet(&planets[planet_count++], "Zarconia", 50);
    initialize_planet(&planets[planet_count++], "Xenon IV", 75);
    initialize_planet(&planets[planet_count++], "Vortigon", 100);
    initialize_planet(&planets[planet_count++], "Quasar Delta", 120);
    initialize_planet(&planets[planet_count++], "Nebulon Prime", 200);
    
    printf("==== Alien Invasion Probability Calculator ====\n");
    printf("Total Planets: %d\n\n", planet_count);

    for (int i = 0; i < planet_count; i++) {
        display_planet_info(&planets[i]);
    }

    double average_prob = calculate_average_invasion_probability(planets, planet_count);
    printf("Average Invasion Probability: %.2f%%\n", average_prob * 100);
    printf("\n");

    double threshold = 0.5; // 50% probability threshold
    list_aliens_above_threshold(planets, planet_count, threshold);

    return 0;
}