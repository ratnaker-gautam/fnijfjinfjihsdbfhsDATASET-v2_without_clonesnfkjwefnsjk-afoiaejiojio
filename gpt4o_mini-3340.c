//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_RESOURCES 3
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int resources[MAX_RESOURCES];
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int collectedResources[MAX_RESOURCES];
} Player;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Tatooine");
    planets[0].resources[0] = rand() % 10 + 1;
    planets[0].resources[1] = rand() % 10 + 1;
    planets[0].resources[2] = rand() % 10 + 1;

    strcpy(planets[1].name, "Hoth");
    planets[1].resources[0] = rand() % 10 + 1;
    planets[1].resources[1] = rand() % 10 + 1;
    planets[1].resources[2] = rand() % 10 + 1;

    strcpy(planets[2].name, "Endor");
    planets[2].resources[0] = rand() % 10 + 1;
    planets[2].resources[1] = rand() % 10 + 1;
    planets[2].resources[2] = rand() % 10 + 1;

    strcpy(planets[3].name, "Mustafar");
    planets[3].resources[0] = rand() % 10 + 1;
    planets[3].resources[1] = rand() % 10 + 1;
    planets[3].resources[2] = rand() % 10 + 1;

    strcpy(planets[4].name, "Dagobah");
    planets[4].resources[0] = rand() % 10 + 1;
    planets[4].resources[1] = rand() % 10 + 1;
    planets[4].resources[2] = rand() % 10 + 1;
}

void initializePlayer(Player *player) {
    printf("Enter your character name: ");
    scanf("%s", player->name);
    for (int i = 0; i < MAX_RESOURCES; i++) {
        player->collectedResources[i] = 0;
    }
}

void displayStatus(Player *player) {
    printf("Player: %s\n", player->name);
    for (int i = 0; i < MAX_RESOURCES; i++) {
        printf("Collected Resource %d: %d\n", i + 1, player->collectedResources[i]);
    }
}

void visitPlanet(Player *player, Planet *planet) {
    printf("Welcome to %s!\n", planet->name);
    printf("Resources available:\n");
    for (int i = 0; i < MAX_RESOURCES; i++) {
        printf("Resource %d: %d\n", i + 1, planet->resources[i]);
    }

    char choice;
    printf("Do you want to collect resources from %s? (y/n): ", planet->name);
    scanf(" %c", &choice);
    if (choice == 'y') {
        for (int i = 0; i < MAX_RESOURCES; i++) {
            player->collectedResources[i] += planet->resources[i];
            planet->resources[i] = 0; // Resources are consumed
        }
        printf("Resources collected!\n");
    } else {
        printf("Moving on...\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random resource generation
    Planet planets[MAX_PLANETS];
    Player player;

    initializePlanets(planets);
    initializePlayer(&player);

    while (1) {
        printf("\n--- Space Adventure ---\n");
        displayStatus(&player);
        
        printf("Choose a planet to visit:\n");
        for (int i = 0; i < MAX_PLANETS; i++) {
            printf("%d. %s\n", i + 1, planets[i].name);
        }
        printf("0. Exit\n");

        int choice;
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Exiting Space Adventure. Goodbye, %s!\n", player.name);
            break;
        } else if (choice >= 1 && choice <= MAX_PLANETS) {
            visitPlanet(&player, &planets[choice - 1]);
        } else {
            printf("Invalid choice! Please select a valid planet.\n");
        }
    }

    return 0;
}