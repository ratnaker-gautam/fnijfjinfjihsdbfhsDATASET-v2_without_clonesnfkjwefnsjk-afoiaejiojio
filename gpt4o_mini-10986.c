//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources;
} Planet;

typedef struct {
    int collectedResources;
    int health;
} Player;

void initializePlanets(Planet planets[], int count) {
    const char *planetNames[] = {"Zyphor", "Draxon", "Voltar", "Nebulon", "Xandar"};
    for (int i = 0; i < count; i++) {
        strncpy(planets[i].name, planetNames[i], MAX_NAME_LENGTH);
        planets[i].resources = rand() % 100; // Random resources between 0-99
    }
}

void displayPlanets(Planet planets[], int count) {
    printf("Available planets:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Resources: %d)\n", i + 1, planets[i].name, planets[i].resources);
    }
}

void visitPlanet(Planet *planet, Player *player) {
    printf("You have arrived at %s.\n", planet->name);
    if (planet->resources > 0) {
        printf("You found %d resources here!\n", planet->resources);
        player->collectedResources += planet->resources;
        planet->resources = 0; // resources are depleted after collection
    } else {
        printf("Unfortunately, this planet is resource-depleted.\n");
    }
}

void printStatus(Player *player) {
    printf("Player Status:\n");
    printf("Collected Resources: %d\n", player->collectedResources);
    printf("Health: %d\n", player->health);
}

int main() {
    srand(time(NULL)); // Seed random number generator

    Planet planets[MAX_PLANETS];
    Player player = {0, 100}; // Player starts with 100 health
    int choice;

    initializePlanets(planets, MAX_PLANETS);
    
    printf("Welcome to the Space Adventure!\n");

    while (1) {
        printf("\n");
        displayPlanets(planets, MAX_PLANETS);
        
        printf("Choose a planet to visit (1-%d) or 0 to exit: ", MAX_PLANETS);
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Thank you for playing! You collected %d resources.\n", player.collectedResources);
            break;
        }
        
        if (choice < 1 || choice > MAX_PLANETS) {
            printf("Invalid choice! Please choose a valid planet.\n");
            continue;
        }

        visitPlanet(&planets[choice - 1], &player);
        printStatus(&player);
        
        // Simulate an encounter with an alien
        if (rand() % 10 < 3) { // 30% chance to encounter an alien
            printf("An alien appeared! You lost 10 health points.\n");
            player.health -= 10;
            if (player.health <= 0) {
                printf("You have perished in space...\n");
                break;
            }
        }
    }
    
    return 0;
}