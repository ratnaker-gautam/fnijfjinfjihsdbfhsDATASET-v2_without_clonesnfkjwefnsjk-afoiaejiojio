//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 50
#define MAP_SIZE 5

typedef struct {
    char name[MAX_NAME_LENGTH];
} Item;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
} Player;

typedef struct {
    int x;
    int y;
} Position;

Item items[MAX_ITEMS];
Player player;
Position playerPosition;

void setupItems() {
    strcpy(items[0].name, "Sword");
    strcpy(items[1].name, "Shield");
    strcpy(items[2].name, "Potion");
    strcpy(items[3].name, "Key");
    strcpy(items[4].name, "Map");
}

void initializePlayer() {
    strcpy(player.name, "Hero");
    player.health = 100;
    playerPosition.x = 0;
    playerPosition.y = 0;
}

void displayStatus() {
    printf("Player: %s | Health: %d | Position: (%d, %d)\n",
           player.name, player.health, playerPosition.x, playerPosition.y);
}

void displayItems() {
    printf("Items in your inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strlen(items[i].name) > 0) {
            printf("- %s\n", items[i].name);
        }
    }
}

void move(char direction) {
    switch (direction) {
        case 'w':
            if (playerPosition.y > 0) playerPosition.y--;
            break;
        case 's':
            if (playerPosition.y < MAP_SIZE - 1) playerPosition.y++;
            break;
        case 'a':
            if (playerPosition.x > 0) playerPosition.x--;
            break;
        case 'd':
            if (playerPosition.x < MAP_SIZE - 1) playerPosition.x++;
            break;
        default:
            printf("Invalid direction! Use w/a/s/d to move.\n");
            return;
    }
    printf("Moved to position (%d, %d)\n", playerPosition.x, playerPosition.y);
}

void encounterEnemy() {
    printf("An enemy appears! You have encountered a goblin!\n");
    printf("Do you want to (f)ight or (r)un? ");
    char choice;
    scanf(" %c", &choice);
    
    if (choice == 'f') {
        int enemyHealth = rand() % 50 + 50;
        printf("Fighting the goblin! You have %d health and the goblin has %d health.\n", player.health, enemyHealth);
        while (player.health > 0 && enemyHealth > 0) {
            enemyHealth -= 20;
            player.health -= 10;
            printf("You hit the goblin! Goblin's health: %d\n", enemyHealth);
            printf("Goblin hits you! Your health: %d\n", player.health);
        }
        if (player.health <= 0) {
            printf("You have been defeated by the goblin!\n");
            exit(0);
        } else {
            printf("You defeated the goblin!\n");
        }
    } else if (choice == 'r') {
        printf("You ran away!\n");
        move('s'); // Move back as a result of running away
    } else {
        printf("Invalid option!\n");
    }
}

void collectItem() {
    if (rand() % 2) { // 50% chance to find an item
        int itemIndex = rand() % MAX_ITEMS;
        if (strlen(items[itemIndex].name) > 0) {
            printf("You found a %s!\n", items[itemIndex].name);
            // Remove the item from the pool by clearing its name
            strcpy(items[itemIndex].name, "");
        } else {
            printf("No items to collect here.\n");
        }
    } else {
        printf("No items found this time.\n");
    }
}

int main() {
    srand(time(NULL));
    setupItems();
    initializePlayer();

    char command[10];
    while (1) {
        displayStatus();
        printf("Enter command (move [w/a/s/d], items, encounter, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "move", 4) == 0) {
            move(command[5]);
            collectItem();
        } else if (strcmp(command, "items") == 0) {
            displayItems();
        } else if (strcmp(command, "encounter") == 0) {
            encounterEnemy();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting game. Goodbye!\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
    }
    return 0;
}