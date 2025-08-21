//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_NAME_LENGTH 20
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int isObtained;
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    Item inventory[MAX_ITEMS];
    int itemCount;
} Player;

void initializePlayer(Player *player) {
    strcpy(player->name, "Hero");
    player->health = 100;
    player->itemCount = 0;

    // Initialize inventory
    for (int i = 0; i < MAX_ITEMS; i++) {
        player->inventory[i].isObtained = 0;
    }
}

void printInventory(Player *player) {
    printf("\nYour Inventory:\n");
    for (int i = 0; i < player->itemCount; i++) {
        if (player->inventory[i].isObtained) {
            printf("- %s: %s\n", player->inventory[i].name, player->inventory[i].description);
        }
    }
    if (player->itemCount == 0) {
        printf("Inventory is empty!\n");
    }
}

void addItemToInventory(Player *player, const char *name, const char *description) {
    if (player->itemCount < MAX_ITEMS) {
        strcpy(player->inventory[player->itemCount].name, name);
        strcpy(player->inventory[player->itemCount].description, description);
        player->inventory[player->itemCount].isObtained = 1;
        player->itemCount++;
        printf("You have obtained: %s\n", name);
    } else {
        printf("Inventory is full!\n");
    }
}

void explore() {
    printf("\nYou find yourself in a dark forest. What would you like to do?\n");
    printf("1. Look around\n");
    printf("2. Move forward\n");
    printf("3. Check inventory\n");
    printf("4. Exit game\n");
}

void interactWithEnemy(Player *player) {
    printf("\nAn enemy appears! It's a wild beast!\n");
    printf("You can choose to fight or run away.\n");
    printf("1. Fight\n");
    printf("2. Run\n");

    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You engage in battle!\n");
        if (player->health > 30) {
            printf("You defeated the beast!\n");
        } else {
            printf("You are not strong enough. You take damage and have %d health left.\n", player->health - 30);
        }
    } else if (choice == 2) {
        printf("You ran away safely!\n");
    } else {
        printf("Invalid choice! Try again.\n");
    }
}

int main() {
    Player player;
    initializePlayer(&player);

    printf("Welcome to the Adventure Game!\n");
    while (1) {
        explore();
        int command;
        scanf("%d", &command);

        switch (command) {
            case 1:
                printf("You see something shiny on the ground!\n");
                addItemToInventory(&player, "Shiny Stone", "A beautiful stone that sparkles.");
                break;
            case 2:
                interactWithEnemy(&player);
                break;
            case 3:
                printInventory(&player);
                break;
            case 4:
                printf("Exiting the game. Thank you for playing!\n");
                return 0;
            default:
                printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}