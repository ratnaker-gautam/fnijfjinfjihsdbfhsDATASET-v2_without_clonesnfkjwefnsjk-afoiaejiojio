//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INVENTORY 5
#define BUFFER_SIZE 100

typedef struct {
    char name[20];
    int power;
} Item;

typedef struct {
    int health;
    Item inventory[MAX_INVENTORY];
    int inventoryCount;
} Player;

void initializePlayer(Player *player) {
    player->health = 100;
    player->inventoryCount = 0;
}

void addItemToInventory(Player *player, Item item) {
    if (player->inventoryCount < MAX_INVENTORY) {
        player->inventory[player->inventoryCount++] = item;
        printf("You have obtained: %s\n", item.name);
    } else {
        printf("Your inventory is full! Can't pick up %s.\n", item.name);
    }
}

void displayInventory(Player *player) {
    printf("Your Inventory:\n");
    for (int i = 0; i < player->inventoryCount; i++) {
        printf("%d. %s (Power: %d)\n", i + 1, player->inventory[i].name, player->inventory[i].power);
    }
    if (player->inventoryCount == 0) {
        printf("Your inventory is empty.\n");
    }
}

void encounterEnemy(Player *player) {
    printf("You encounter a wild goblin!\n");
    printf("It attacks you!\n");
    player->health -= 20;
    printf("You lose 20 health! Current health: %d\n", player->health);
    if (player->health <= 0) {
        printf("You have been defeated by the goblin!\n");
        exit(0);
    }
}

void exploreDungeon(Player *player) {
    char choice[BUFFER_SIZE];

    while (1) {
        printf("\nYou are in a dark and damp dungeon.\n");
        printf("What do you want to do?\n");
        printf("1. Look around\n");
        printf("2. Check Inventory\n");
        printf("3. Move forward\n");
        printf("4. Exit Game\n");
        
        fgets(choice, BUFFER_SIZE, stdin);
        
        if (strcmp(choice, "1\n") == 0) {
            printf("You see some glowing mushrooms and an old chest.\n");
            // Randomly decide if the player finds an item
            if (rand() % 2) {
                Item newItem = {"Healing Potion", 20};
                addItemToInventory(player, newItem);
            } else {
                printf("You find nothing of interest.\n");
            }
        } else if (strcmp(choice, "2\n") == 0) {
            displayInventory(player);
        } else if (strcmp(choice, "3\n") == 0) {
            encounterEnemy(player);
        } else if (strcmp(choice, "4\n") == 0) {
            printf("Thank you for playing!\n");
            exit(0);
        } else {
            printf("Invalid choice. Try again.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    Player player;
    initializePlayer(&player);

    printf("Welcome to the Mystery of the Forgotten Dungeon!\n");
    printf("You awaken in a damp dungeon with a flickering torchlight...\n");

    exploreDungeon(&player);

    return 0;
}