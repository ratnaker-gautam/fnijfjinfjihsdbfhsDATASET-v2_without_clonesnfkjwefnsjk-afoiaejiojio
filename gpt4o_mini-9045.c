//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_INVENTORY 3

typedef struct {
    char name[20];
    char description[100];
    int hasAlien; // 0 - no, 1 - yes
} Planet;

typedef struct {
    char name[20];
    char type[20];
} Item;

typedef struct {
    char heroName[20];
    Item inventory[MAX_INVENTORY];
    int inventoryCount;
} Player;

void initializePlanets(Planet planets[]) {
    strcpy(planets[0].name, "Zeta Prime");
    strcpy(planets[0].description, "A lush green planet with friendly aliens.");
    planets[0].hasAlien = 1;
    
    strcpy(planets[1].name, "Mordax");
    strcpy(planets[1].description, "A barren wasteland filled with dangerous creatures.");
    planets[1].hasAlien = 0;
    
    strcpy(planets[2].name, "Galoria");
    strcpy(planets[2].description, "A planet covered in water with intelligent aquatic beings.");
    planets[2].hasAlien = 1;
    
    strcpy(planets[3].name, "Astromeda");
    strcpy(planets[3].description, "A rocky planet known for its rich mineral deposits.");
    planets[3].hasAlien = 0;
    
    strcpy(planets[4].name, "Xenon IV");
    strcpy(planets[4].description, "A mysterious planet filled with strange artifacts.");
    planets[4].hasAlien = 1;
}

void printPlanets(Planet planets[]) {
    printf("Available planets:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d: %s - %s\n", i + 1, planets[i].name, planets[i].description);
    }
}

void explorePlanet(Player *player, Planet *planet) {
    printf("Exploring %s...\n", planet->name);
    if (planet->hasAlien) {
        printf("You encounter friendly aliens!\n");
        printf("You can trade an item with them. Do you have anything?\n");
        if (player->inventoryCount > 0) {
            printf("You can trade:\n");
            for (int i = 0; i < player->inventoryCount; i++) {
                printf("%d: %s (%s)\n", i + 1, player->inventory[i].name, player->inventory[i].type);
            }
            int choice;
            printf("Choose an item to trade (1-%d): ", player->inventoryCount);
            scanf("%d", &choice);
            if (choice >= 1 && choice <= player->inventoryCount) {
                printf("You traded %s for a new item!\n", player->inventory[choice - 1].name);
                player->inventory[choice - 1] = (Item){"Alien Artifact", "Rare"};
            }
        } else {
            printf("You have nothing to trade!\n");
        }
    } else {
        printf("This planet is desolate and has no life.\n");
    }
}

void addItem(Player *player, const char *name, const char *type) {
    if (player->inventoryCount < MAX_INVENTORY) {
        strcpy(player->inventory[player->inventoryCount].name, name);
        strcpy(player->inventory[player->inventoryCount].type, type);
        player->inventoryCount++;
        printf("You acquired %s!\n", name);
    } else {
        printf("Your inventory is full! Drop an item first.\n");
    }
}

void dropItem(Player *player) {
    if (player->inventoryCount > 0) {
        printf("You have the following items:\n");
        for (int i = 0; i < player->inventoryCount; i++) {
            printf("%d: %s (%s)\n", i + 1, player->inventory[i].name, player->inventory[i].type);
        }
        int choice;
        printf("Choose an item to drop (1-%d): ", player->inventoryCount);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= player->inventoryCount) {
            printf("You dropped %s.\n", player->inventory[choice - 1].name);
            for (int j = choice - 1; j < player->inventoryCount - 1; j++) {
                player->inventory[j] = player->inventory[j + 1];
            }
            player->inventoryCount--;
        }
    } else {
        printf("You have no items to drop!\n");
    }
}

void gameLoop(Player *player, Planet planets[]) {
    int choice;
    while (1) {
        printf("\nWhat would you like to do?\n");
        printf("1: Explore a planet\n");
        printf("2: Acquire an item\n");
        printf("3: Drop an item\n");
        printf("4: Exit game\n");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printPlanets(planets);
                printf("Choose a planet to explore (1-%d): ", MAX_PLANETS);
                scanf("%d", &choice);
                if (choice >= 1 && choice <= MAX_PLANETS) {
                    explorePlanet(player, &planets[choice - 1]);
                } else {
                    printf("Invalid choice.\n");
                }
                break;
            case 2:
                addItem(player, "Space Food", "Consumable");
                break;
            case 3:
                dropItem(player);
                break;
            case 4:
                printf("Exiting the game. Safe travels, %s!\n", player->heroName);
                return;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {
    Player player;
    Planet planets[MAX_PLANETS];
    
    printf("Enter your hero name: ");
    scanf("%19s", player.heroName);
    player.inventoryCount = 0;

    initializePlanets(planets);
    gameLoop(&player, planets);
    
    return 0;
}