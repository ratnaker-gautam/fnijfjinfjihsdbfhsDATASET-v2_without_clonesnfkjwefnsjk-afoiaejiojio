//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TOTAL_SHELTERS 10
#define TOTAL_RESOURCES 5

enum ResourceType {
    WATER = 0b00001,
    FOOD = 0b00010,
    MEDICINE = 0b00100,
    WEAPONS = 0b01000,
    AMMO = 0b10000,
};

// Struct to represent a shelter
typedef struct {
    int id;
    int resources; // Bitmask for resources
} Shelter;

// Function to display available resources for a shelter
void displayResources(Shelter shelter) {
    printf("Shelter %d resources:\n", shelter.id);
    if (shelter.resources & WATER)
        printf(" - Water\n");
    if (shelter.resources & FOOD)
        printf(" - Food\n");
    if (shelter.resources & MEDICINE)
        printf(" - Medicine\n");
    if (shelter.resources & WEAPONS)
        printf(" - Weapons\n");
    if (shelter.resources & AMMO)
        printf(" - Ammo\n");
    printf("\n");
}

// Function to gather resources from a shelter
void gatherResources(Shelter* shelter, int resource) {
    printf("Attempting to gather resources from Shelter %d...\n", shelter->id);
    if (shelter->resources & resource) {
        printf("Resources gathered successfully!\n");
        shelter->resources &= ~resource; // Remove resource from shelter
    } else {
        printf("No resources of this type available!\n");
    }
}

// Function to explore and find resources (simulate random resource allocation)
void exploreShelter(Shelter* shelter) {
    int foundResources = rand() % 31; // Random resource bitmask from 0-31
    shelter->resources |= foundResources; // Add resources found
    printf("Explored Shelter %d and found resources: %d\n", shelter->id, foundResources);
}

// Function to combine resources from multiple shelters
int combineResources(Shelter shelters[], int count) {
    int combinedResources = 0;
    for (int i = 0; i < count; i++) {
        combinedResources |= shelters[i].resources; // Combine resource bitmasks
    }
    return combinedResources;
}

// Function to display combined resources from multiple shelters
void displayCombinedResources(int resources) {
    printf("Combined resources available from shelters:\n");
    if (resources & WATER)
        printf(" - Water\n");
    if (resources & FOOD)
        printf(" - Food\n");
    if (resources & MEDICINE)
        printf(" - Medicine\n");
    if (resources & WEAPONS)
        printf(" - Weapons\n");
    if (resources & AMMO)
        printf(" - Ammo\n");
    printf("\n");
}

int main() {
    srand(time(NULL)); // Initialize random seed

    Shelter shelters[TOTAL_SHELTERS];

    // Initialize shelters and randomly assign resources
    for (int i = 0; i < TOTAL_SHELTERS; i++) {
        shelters[i].id = i + 1;
        shelters[i].resources = 0; // Start with no resources
        exploreShelter(&shelters[i]); // Randomly explore and find resources
        displayResources(shelters[i]);
    }

    // Combine resources from all shelters
    int combinedResources = combineResources(shelters, TOTAL_SHELTERS);
    displayCombinedResources(combinedResources);

    // Example of gathering resources
    for (int i = 0; i < TOTAL_SHELTERS; i++) {
        gatherResources(&shelters[i], FOOD); // Attempt to gather food from each shelter
    }

    // Display remaining resources after gathering
    for (int i = 0; i < TOTAL_SHELTERS; i++) {
        displayResources(shelters[i]);
    }

    return 0;
}