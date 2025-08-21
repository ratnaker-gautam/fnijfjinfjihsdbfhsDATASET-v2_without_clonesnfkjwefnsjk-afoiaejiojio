//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_SAMPLES 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float distance;
    float sampleData[MAX_SAMPLES];
} Planet;

void initializePlanets(Planet planets[], int count) {
    const char *names[] = {"Mars", "Venus", "Jupiter", "Saturn", "Neptune"};
    
    for (int i = 0; i < count; i++) {
        strncpy(planets[i].name, names[i], MAX_NAME_LENGTH);
        planets[i].distance = (i + 1) * 1.5e8 + (rand() % 500000);  // Randomized distance
        for (int j = 0; j < MAX_SAMPLES; j++) {
            planets[i].sampleData[j] = ((float)(rand() % 100)) / 10; // Sample data
        }
    }
}

void displayPlanetData(const Planet planets[], int count) {
    printf("Planet Data:\n");
    
    for (int i = 0; i < count; i++) {
        printf("Name: %s | Distance: %.2f million km | Samples: ", planets[i].name, planets[i].distance / 1e6);
        for (int j = 0; j < MAX_SAMPLES; j++) {
            printf("%.1f ", planets[i].sampleData[j]);
        }
        printf("\n");
    }
}

void explorePlanet(const Planet *planet) {
    printf("\nExploring %s...\n", planet->name);
    for (int j = 0; j < MAX_SAMPLES; j++) {
        printf("Sample %d: %.1f\n", j + 1, planet->sampleData[j]);
    }
    printf("Exploration of %s complete.\n", planet->name);
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    Planet planets[MAX_PLANETS];
    
    // Initialize the planets
    initializePlanets(planets, MAX_PLANETS);
    
    // Display planet data
    displayPlanetData(planets, MAX_PLANETS);
    
    // Space exploration menu
    int choice = 0;
    
    while (choice != -1) {
        printf("\nEnter the planet number to explore (1-%d) or -1 to exit: ", MAX_PLANETS);
        scanf("%d", &choice);
        
        if (choice >= 1 && choice <= MAX_PLANETS) {
            explorePlanet(&planets[choice - 1]);
        } else if (choice != -1) {
            printf("Invalid choice. Please select a valid planet number.\n");
        }
    }
    
    printf("Thank you for exploring the universe!\n");
    return 0;
}