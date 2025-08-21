//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Welcome to the Wasteland!
// You are tasked to guide a band of scavengers through a desolate land, collecting precious resources and fighting off the perils of the post-apocalyptic world.

// Define the scavengers' stats
typedef struct {
    char name[20];
    int strength;
    int agility;
    int intelligence;
} Scavenger;

// Define the resources
typedef struct {
    char name[20];
    int value;
    int weight;
} Resource;

// Define the perils
typedef struct {
    char name[20];
    int damage;
    int probability;
} Peril;

// Initialize the scavengers
Scavenger scavengers[] = {
    {"Ash", 10, 8, 6},
    {"Raven", 8, 10, 4},
    {"Bolt", 6, 4, 10},
};

// Initialize the resources
Resource resources[] = {
    {"Water", 100, 10},
    {"Food", 80, 20},
    {"Medicine", 120, 10},
    {"Fuel", 60, 30},
    {"Ammunition", 100, 15},
};

// Initialize the perils
Peril perils[] = {
    {"Radroaches", 10, 50},
    {"Ghouls", 20, 30},
    {"Raiders", 30, 10},
};

// Function to sort the scavengers by strength
void sort_scavengers_by_strength(Scavenger* scavengers, int num_scavengers) {
    for (int i = 0; i < num_scavengers - 1; i++) {
        for (int j = i + 1; j < num_scavengers; j++) {
            if (scavengers[i].strength < scavengers[j].strength) {
                Scavenger temp = scavengers[i];
                scavengers[i] = scavengers[j];
                scavengers[j] = temp;
            }
        }
    }
}

// Function to sort the resources by value
void sort_resources_by_value(Resource* resources, int num_resources) {
    for (int i = 0; i < num_resources - 1; i++) {
        for (int j = i + 1; j < num_resources; j++) {
            if (resources[i].value < resources[j].value) {
                Resource temp = resources[i];
                resources[i] = resources[j];
                resources[j] = temp;
            }
        }
    }
}

// Function to sort the perils by damage
void sort_perils_by_damage(Peril* perils, int num_perils) {
    for (int i = 0; i < num_perils - 1; i++) {
        for (int j = i + 1; j < num_perils; j++) {
            if (perils[i].damage < perils[j].damage) {
                Peril temp = perils[i];
                perils[i] = perils[j];
                perils[j] = temp;
            }
        }
    }
}

// Main function
int main() {
    // Sort the scavengers by strength
    sort_scavengers_by_strength(scavengers, sizeof(scavengers) / sizeof(Scavenger));

    // Sort the resources by value
    sort_resources_by_value(resources, sizeof(resources) / sizeof(Resource));

    // Sort the perils by damage
    sort_perils_by_damage(perils, sizeof(perils) / sizeof(Peril));

    // Print the sorted data
    printf("Scavengers:\n");
    for (int i = 0; i < sizeof(scavengers) / sizeof(Scavenger); i++) {
        printf("%s: Strength %d, Agility %d, Intelligence %d\n", scavengers[i].name, scavengers[i].strength, scavengers[i].agility, scavengers[i].intelligence);
    }

    printf("\nResources:\n");
    for (int i = 0; i < sizeof(resources) / sizeof(Resource); i++) {
        printf("%s: Value %d, Weight %d\n", resources[i].name, resources[i].value, resources[i].weight);
    }

    printf("\nPerils:\n");
    for (int i = 0; i < sizeof(perils) / sizeof(Peril); i++) {
        printf("%s: Damage %d, Probability %d\n", perils[i].name, perils[i].damage, perils[i].probability);
    }

    return 0;
}