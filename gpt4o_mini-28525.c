//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_OF_PLANETS 10
#define NUM_OF_SPECIES 5

typedef struct {
    char name[50];
    float probability_of_invasion;
} AlienSpecies;

float generate_random_probability() {
    return (float)rand() / RAND_MAX; // Random float between 0 and 1
}

void initialize_species(AlienSpecies species[]) {
    const char* species_names[NUM_OF_SPECIES] = {
        "Zorgon",
        "Blorptar",
        "Xentron",
        "Glarbiton",
        "Nexom"
    };

    for (int i = 0; i < NUM_OF_SPECIES; i++) {
        strncpy(species[i].name, species_names[i], 50);
        species[i].probability_of_invasion = generate_random_probability();
    }
}

void simulate_invasion(float planet_probabilities[NUM_OF_PLANETS], AlienSpecies species[]) {
    printf("Simulating Alien Invasion Probability across planets...\n");
    for (int i = 0; i < NUM_OF_PLANETS; i++) {
        float total_probability = 0;
        printf("Planet %d:\n", i + 1);
        for (int j = 0; j < NUM_OF_SPECIES; j++) {
            float invasion_chance = planet_probabilities[i] * species[j].probability_of_invasion;
            total_probability += invasion_chance;
            printf("  Species %s has a %f chance of invading.\n", species[j].name, invasion_chance);
        }
        printf("  Total invasion probability for Planet %d is: %f\n\n", i + 1, total_probability);
    }
}

void display_probabilities(float probabilities[]) {
    printf("Invasion probabilities for the planets:\n");
    for (int i = 0; i < NUM_OF_PLANETS; i++) {
        printf("  Planet %d has an invasion probability of: %f\n", i + 1, probabilities[i]);
    }
}

int main() {
    srand(time(NULL));

    AlienSpecies species[NUM_OF_SPECIES];
    float planet_probabilities[NUM_OF_PLANETS];

    // Initialize alien species
    initialize_species(species);

    // Generate random invasion probabilities for each planet
    for (int i = 0; i < NUM_OF_PLANETS; i++) {
        planet_probabilities[i] = generate_random_probability();
    }

    // Display the probabilities for each planet
    display_probabilities(planet_probabilities);
    
    // Simulate and display the invasion scenarios
    simulate_invasion(planet_probabilities, species);

    return 0;
}