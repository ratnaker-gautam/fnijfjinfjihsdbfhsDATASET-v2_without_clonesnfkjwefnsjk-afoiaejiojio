//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_RESOURCE_NAME 20
#define MAX_ALIEN_NAME 20

typedef struct {
    char name[MAX_PLANETS][MAX_RESOURCE_NAME];
    int resources[MAX_PLANETS];
    int alien_encounters[MAX_PLANETS];
} Galaxy;

void initializeGalaxy(Galaxy *galaxy) {
    const char *planetNames[MAX_PLANETS] = {"Zentara", "Orionis", "Voltra", "Lunara", "Draxon"};
    srand(time(NULL));
    
    for (int i = 0; i < MAX_PLANETS; i++) {
        strcpy(galaxy->name[i], planetNames[i]);
        galaxy->resources[i] = rand() % 100; // Random resources between 0 and 99
        galaxy->alien_encounters[i] = rand() % 2; // 0 or 1 for alien encounter
    }
}

void displayGalaxy(Galaxy *galaxy) {
    printf("Available Planets for Exploration:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d. %s (Resources: %d, Alien Encounter: %s)\n", 
               i + 1, galaxy->name[i], galaxy->resources[i], 
               galaxy->alien_encounters[i] ? "Yes" : "No");
    }
}

void explorePlanet(Galaxy *galaxy, int planetIndex) {
    printf("Exploring planet: %s\n", galaxy->name[planetIndex]);
    
    if (galaxy->alien_encounters[planetIndex]) {
        printf("An alien appears! Prepare for an encounter!\n");
        printf("Do you want to fight (1) or negotiate (2)? ");
        int choice;
        scanf("%d", &choice);
        
        if (choice == 1) {
            printf("You bravely fought the alien and won!\n");
            galaxy->resources[planetIndex] += 20; // Gained resources
        } else {
            printf("You negotiated a truce and received some resources.\n");
            galaxy->resources[planetIndex] += 10; // Gained resources
        }
    } else {
        printf("No alien encounters!\ You found %d resources on the planet.\n", galaxy->resources[planetIndex]);
    }
    
    printf("Resources after exploration on %s: %d\n", galaxy->name[planetIndex], galaxy->resources[planetIndex]);
}

int main() {
    Galaxy galaxy;
    initializeGalaxy(&galaxy);
    
    int choice;
    while (1) {
        displayGalaxy(&galaxy);
        printf("Choose a planet to explore (1-%d), or 0 to exit: ", MAX_PLANETS);
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Thank you for exploring the galaxy!\n");
            break;
        } else if (choice < 1 || choice > MAX_PLANETS) {
            printf("Invalid choice, please select a valid planet.\n");
        } else {
            explorePlanet(&galaxy, choice - 1);
        }
    }
    
    return 0;
}