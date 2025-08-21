//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define NUM_CITIES 5
#define NUM_FORESTS 3
#define NUM_VILLAGERS 100

typedef struct {
    char *name;
    int population;
    int alien_chance; // Percentage chance of alien invasion
} City;

typedef struct {
    char *name;
    int alien_residence_prob; // Percentage probability of aliens residing
} Forest;

typedef struct {
    int villagers_spawned;
    int chance_of_being_abducted;
} Villager;

City cities[NUM_CITIES] = {
    {"Dreyoria", 1200, 20},
    {"Galdurheim", 750, 15},
    {"Sandoval", 600, 25},
    {"Eldenborough", 900, 18},
    {"Ashwood", 400, 30}
};

Forest forests[NUM_FORESTS] = {
    {"Blackwood", 10},
    {"Whispering Pines", 5},
    {"Crimson Grove", 20}
};

Villager villagers[NUM_VILLAGERS];

void initialize_villagers() {
    for (int i = 0; i < NUM_VILLAGERS; i++) {
        villagers[i].villagers_spawned = rand() % 50 + 1; // Between 1 and 50 villagers
        villagers[i].chance_of_being_abducted = rand() % 100 + 1; // Percentage chance
    }
}

void calculate_invasion_probability() {
    int total_invasion_chance = 0;

    for (int i = 0; i < NUM_CITIES; i++) {
        total_invasion_chance += (cities[i].population * cities[i].alien_chance) / 100;
    }

    printf("Total Invasion Probability from Cities: %d\n", total_invasion_chance);

    int total_forest_prob = 0;

    for (int j = 0; j < NUM_FORESTS; j++) {
        total_forest_prob += forests[j].alien_residence_prob;
    }

    printf("Total Invasion Probability from Forests: %d\n", total_forest_prob);

    int villagers_abducted = 0;
    for (int k = 0; k < NUM_VILLAGERS; k++) {
        if (villagers[k].chance_of_being_abducted <= 30) { // 30% chance of abduction
            villagers_abducted++;
        }
    }

    printf("Total Villagers Abducted: %d\n", villagers_abducted);

    int overall_invasion_probability = total_invasion_chance + total_forest_prob + villagers_abducted;
    
    printf("Overall Alien Invasion Probability: %d\n", overall_invasion_probability);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    printf("=== Welcome to the Alien Invasion Probability Calculator ===\n");
    printf("In the realm of Mythoria, let us calculate the likelihood of alien invasion!\n");

    initialize_villagers();

    calculate_invasion_probability();

    printf("May the odds be in your favor, noble traveler!\n");
    
    return 0;
}