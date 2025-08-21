//GPT-4o-mini DATASET v1.0 Category: Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 5
#define ROOM_DESC_LENGTH 100
#define ITEM_NAME_LENGTH 30

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int collected;  // 1 if collected, 0 otherwise
} Item;

typedef struct {
    char description[ROOM_DESC_LENGTH];
    int roomId;
    Item items[MAX_ITEMS];
    int numItems;
} Room;

typedef struct {
    char name[50];
    int health;
} Enemy;

Room rooms[MAX_ROOMS];
Enemy enemy;
int currentRoomId = 0;
int playerHealth = 100;

void initializeRooms() {
    strcpy(rooms[0].description, "You are in a dark room. There are discarded items on the floor.");
    rooms[0].roomId = 0;
    rooms[0].numItems = 2;
    strcpy(rooms[0].items[0].name, "Flashlight");
    rooms[0].items[0].collected = 0;
    strcpy(rooms[0].items[1].name, "Old Key");
    rooms[0].items[1].collected = 0;

    strcpy(rooms[1].description, "You are in a hallway. There is a door to the north.");
    rooms[1].roomId = 1;
    rooms[1].numItems = 1;
    strcpy(rooms[1].items[0].name, "Map");
    rooms[1].items[0].collected = 0;

    strcpy(rooms[2].description, "You are in the garden. There are strange plants here.");
    rooms[2].roomId = 2;
    rooms[2].numItems = 0;

    strcpy(rooms[3].description, "You have entered a library. Books are scattered everywhere.");
    rooms[3].roomId = 3;
    rooms[3].numItems = 1;
    strcpy(rooms[3].items[0].name, "Ancient Tome");
    rooms[3].items[0].collected = 0;

    strcpy(rooms[4].description, "You encounter a menacing creature. Prepare for battle!");
    rooms[4].roomId = 4;
    rooms[4].numItems = 0;
}

void initializeEnemy() {
    strcpy(enemy.name, "Goblin");
    enemy.health = 30;
}

void displayCurrentRoom() {
    printf("\nCurrent Room: %s\n", rooms[currentRoomId].description);
    if (rooms[currentRoomId].numItems > 0) {
        printf("Items available in this room:\n");
        for (int i = 0; i < rooms[currentRoomId].numItems; i++) {
            if (!rooms[currentRoomId].items[i].collected) {
                printf("- %s\n", rooms[currentRoomId].items[i].name);
            }
        }
    }
}

void collectItem(char *itemName) {
    for (int i = 0; i < rooms[currentRoomId].numItems; i++) {
        if (strcmp(itemName, rooms[currentRoomId].items[i].name) == 0 && !rooms[currentRoomId].items[i].collected) {
            rooms[currentRoomId].items[i].collected = 1;
            printf("You collected: %s\n", itemName);
            return;
        }
    }
    printf("Item %s not found in this room.\n", itemName);
}

void attackEnemy() {
    while (enemy.health > 0 && playerHealth > 0) {
        printf("You attack the %s!\n", enemy.name);
        enemy.health -= 10; // fixed damage for simplicity
        printf("Enemy health: %d\n", enemy.health);
        
        if (enemy.health > 0) {
            printf("%s attacks you!\n", enemy.name);
            playerHealth -= 10; // fixed damage for simplicity
            printf("Your health: %d\n\n", playerHealth);
        }
    }
    if (playerHealth <= 0) {
        printf("You were defeated!\n");
        exit(0);
    } else {
        printf("You defeated the %s!\n", enemy.name);
    }
}

int main() {
    char action[50];
    int gameRunning = 1;

    initializeRooms();
    initializeEnemy();

    printf("Welcome to the Adventure Game!\n");

    while (gameRunning) {
        displayCurrentRoom();
        
        printf("What do you want to do? (collect [item_name], attack, exit)\n");
        fgets(action, sizeof(action), stdin);
        action[strcspn(action, "\n")] = 0;  // remove newline character

        if (strncmp(action, "collect", 7) == 0) {
            char *itemName = &action[8];
            collectItem(itemName);
        } else if (strcmp(action, "attack") == 0 && currentRoomId == 4) {
            attackEnemy();
            gameRunning = 0; // End game after fighting
        } else if (strcmp(action, "exit") == 0) {
            gameRunning = 0;
        } else {
            printf("Invalid action.\n");
        }
    }

    printf("Thank you for playing!\n");
    return 0;
}