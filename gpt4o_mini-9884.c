//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COLONIES 100
#define MAX_DAYS 30

typedef struct {
    char name[50];
    int population;
    float technology_level; // Dummy representation of defense technology
} AlienColony;

typedef struct {
    AlienColony colonies[MAX_COLONIES];
    int colony_count;
} AlienInvasion;

// Function prototypes
void initialize_colonies(AlienInvasion *invasion);
void calculate_probability(AlienInvasion *invasion);
void display_probabilities(AlienInvasion *invasion);
float calculate_invasion_probability(AlienColony colony);
void run_simulation(AlienInvasion *invasion);

int main() {
    AlienInvasion invasion;
    initialize_colonies(&invasion);
    run_simulation(&invasion);
    return 0;
}

void initialize_colonies(AlienInvasion *invasion) {
    printf("Initializing alien colonies...\n");
  
    // Seed random number generation
    srand(time(NULL));
  
    invasion->colony_count = 0;

    // Create random alien colonies
    for (int i = 0; i < MAX_COLONIES; i++) {
        AlienColony colony;
        
        // Random name generation
        snprintf(colony.name, sizeof(colony.name), "Colony-%d", i + 1);
        colony.population = rand() % 100000 + 1000; // Population between 1000 and 100000
        colony.technology_level = (float)(rand() % 100) / 100; // Technology level between 0.0 and 1.0
        
        invasion->colonies[invasion->colony_count++] = colony;
    }
    printf("Finished initializing %d alien colonies.\n", invasion->colony_count);
}

void calculate_probability(AlienInvasion *invasion) {
    printf("\nCalculating invasion probabilities for each colony...\n");
    
    for (int i = 0; i < invasion->colony_count; i++) {
        float probability = calculate_invasion_probability(invasion->colonies[i]);
        printf("Invasion probability for %s: %.2f%%\n", invasion->colonies[i].name, probability);
    }
}

float calculate_invasion_probability(AlienColony colony) {
    // Base probability based on random factors
    float base_probability = (float)(rand() % 100) / 100;

    // Adjust based on population and technology level
    base_probability += (colony.population / 1000000.0) * 0.5; // Adjust for population
    base_probability -= (colony.technology_level * 0.5); // Adjust down for higher technology level

    // Ensure the probability does not exceed 1.0
    return base_probability > 1.0 ? 1.0 : base_probability * 100; // Return in percentage
}

void display_probabilities(AlienInvasion *invasion) {
    printf("\nDisplaying invasion probabilities...\n");
    
    for (int i = 0; i < invasion->colony_count; i++) {
        printf("Colony Name: %s, Population: %d, Technology Level: %.2f\n", 
               invasion->colonies[i].name, 
               invasion->colonies[i].population, 
               invasion->colonies[i].technology_level);
    }
}

void run_simulation(AlienInvasion *invasion) {
    display_probabilities(invasion);
    calculate_probability(invasion);
}