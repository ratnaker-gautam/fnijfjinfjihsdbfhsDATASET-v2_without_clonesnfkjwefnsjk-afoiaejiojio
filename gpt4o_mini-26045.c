//GPT-4o-mini DATASET v1.0 Category: Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_INVENTORY 5
#define MAX_ENCOUNTER_OPTIONS 3

typedef struct {
    char name[20];
    int health;
} Player;

typedef struct {
    char name[20];
    char description[100];
    int health;
} Creature;

typedef struct {
    char name[20];
} Item;

Player player;
Item inventory[MAX_INVENTORY];
int inventoryCount = 0;

const Creature creatures[] = {
    {"Goblin", "A nasty little creature with green skin.", 20},
    {"Elf", "A magical being known for their archery skills.", 30},
    {"Dragon", "A fearsome beast that breathes fire.", 50}
};

void initializePlayer() {
    strcpy(player.name, "Adventurer");
    player.health = 100;
}

void addItemToInventory(const char *itemName) {
    if (inventoryCount < MAX_INVENTORY) {
        strcpy(inventory[inventoryCount].name, itemName);
        inventoryCount++;
        printf("%s has been added to your inventory.\n", itemName);
    } else {
        printf("Inventory is full! Can't add %s.\n", itemName);
    }
}

void showInventory() {
    printf("Your inventory:\n");
    for (int i = 0; i < inventoryCount; i++) {
        printf("- %s\n", inventory[i].name);
    }
}

void encounterCreature() {
    srand(time(NULL));
    int creatureIndex = rand() % (sizeof(creatures) / sizeof(creatures[0]));
    
    printf("You encountered a wild %s!\n", creatures[creatureIndex].name);
    printf("%s\n", creatures[creatureIndex].description);
    
    while (1) {
        printf("What do you want to do?\n");
        printf("1. Fight\n2. Run\n3. Escape in a mystical fog\n");
        
        int choice;
        scanf("%d", &choice);
        
        if (choice == 1) {
            printf("You bravely fight the %s!\n", creatures[creatureIndex].name);
            printf("You dealt %d damage.\n", player.health / 2);
            printf("You lost 30 health points after the battle.\n");
            player.health -= 30;
            printf("Your health is now: %d\n", player.health);
            if (player.health <= 0) {
                printf("You have been defeated. Game Over!\n");
                exit(0);
            }
            break;
        } else if (choice == 2) {
            printf("You run away safely!\n");
            break;
        } else if (choice == 3) {
            printf("You escape in a mystical fog.\n");
            addItemToInventory("Misty Veil");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
}

void explore() {
    printf("You step deeper into the enchanted forest...\n");
    encounterCreature();
}

int main() {
    initializePlayer();
    
    printf("Welcome to the Enchanted Forest Game, %s!\n", player.name);
    
    while (1) {
        printf("\nYour health: %d\n", player.health);
        printf("What do you want to do?\n");
        printf("1. Explore the forest\n2. Check inventory\n3. Quit\n");
        
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                explore();
                break;
            case 2:
                showInventory();
                break;
            case 3:
                printf("Thank you for playing! Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}