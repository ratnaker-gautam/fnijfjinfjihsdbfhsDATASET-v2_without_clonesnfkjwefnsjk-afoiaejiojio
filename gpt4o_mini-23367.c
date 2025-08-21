//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    int health;
    int attackPower;
} Character;

typedef struct {
    char name[50];
    int hasItem;
} Location;

void initializeCharacter(Character *player) {
    strcpy(player->name, "Adventurer");
    player->health = 100;
    player->attackPower = 20;
}

void initializeLocations(Location *locations) {
    strcpy(locations[0].name, "Enchanted Forest");
    locations[0].hasItem = 0; // No item at start

    strcpy(locations[1].name, "Abandoned Castle");
    locations[1].hasItem = 1; // Item is here

    strcpy(locations[2].name, "Cave of Secrets");
    locations[2].hasItem = 0; // No item here
}

void printLocations(Location *locations) {
    printf("Locations:\n");
    for (int i = 0; i < 3; i++) {
        printf("%d: %s\n", i + 1, locations[i].name);
    }
}

void battle(Character *player) {
    int enemyHealth = 50;
    printf("A wild enemy appears! Battle begins...\n");

    while(player->health > 0 && enemyHealth > 0) {
        int playerAttack = rand() % player->attackPower + 1;
        int enemyAttack = rand() % 10 + 1;

        enemyHealth -= playerAttack;
        player->health -= enemyAttack;

        printf("You dealt %d damage to the enemy!\n", playerAttack);
        printf("The enemy dealt %d damage to you!\n", enemyAttack);
    }

    if (player->health > 0) {
        printf("You defeated the enemy!\n");
    } else {
        printf("You have been defeated...\n");
        exit(0);
    }
}

void exploreLocation(Character *player, Location *locations, int currentLocation) {
    printf("You are in %s.\n", locations[currentLocation].name);

    if (locations[currentLocation].hasItem) {
        printf("You found a Golden Algorithm!\n");
        locations[currentLocation].hasItem = 0; // Mark item as collected
    } else {
        printf("There is nothing of interest here.\n");
    }

    battle(player); // Engage in battle after exploring
}

int main() {
    srand(time(NULL));
    Character player;
    Location locations[3];

    initializeCharacter(&player);
    initializeLocations(locations);

    printf("Welcome to 'The Quest for the Golden Algorithm'!\n");

    while (1) {
        printLocations(locations);
        printf("Choose your location (1-3): ");
        
        int choice;
        scanf("%d", &choice);

        if (choice < 1 || choice > 3) {
            printf("Invalid choice, please select a number between 1 and 3.\n");
        } else {
            exploreLocation(&player, locations, choice - 1);
        }

        if (player.health <= 0) {
            printf("Game Over.\n");
            break;
        }
    }

    return 0;
}