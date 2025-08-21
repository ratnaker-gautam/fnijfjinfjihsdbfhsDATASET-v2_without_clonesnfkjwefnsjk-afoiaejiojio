//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM_DESC 100
#define MAX_INVENTORY 5
#define MAX_TREASURE 3

typedef struct {
    char description[MAX_ROOM_DESC];
    int hasTreasure;
} Room;

typedef struct {
    char inventory[MAX_INVENTORY][30];
    int itemCount;
} Player;

void setupDungeon(Room dungeon[], int roomCount);
void displayRoom(Room *currentRoom);
void getInput(char *input);
void moveToRoom(Room *currentRoom, int *currentRoomIdx, int newRoomIdx);
void collectTreasure(Room *currentRoom, Player *player);
void printInventory(Player *player);

int main() {
    Room dungeon[5];
    Player player = { .itemCount = 0 };
    int currentRoomIdx = 0;
    char command[30];

    setupDungeon(dungeon, 5);
    
    printf("Welcome to Dungeon Explorer!\n");
    printf("Type 'help' for a list of commands.\n");

    while (1) {
        displayRoom(&dungeon[currentRoomIdx]);
        getInput(command);
        
        if (strcmp(command, "exit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strcmp(command, "help") == 0) {
            printf("Commands: goto <room_number>, collect, inventory, exit\n");
        } else if (strncmp(command, "goto ", 5) == 0) {
            int newRoomIdx = atoi(command + 5);
            if (newRoomIdx >= 0 && newRoomIdx < 5) {
                moveToRoom(&dungeon[currentRoomIdx], &currentRoomIdx, newRoomIdx);
            } else {
                printf("Invalid room number! Enter a number between 0 and 4.\n");
            }
        } else if (strcmp(command, "collect") == 0) {
            collectTreasure(&dungeon[currentRoomIdx], &player);
        } else if (strcmp(command, "inventory") == 0) {
            printInventory(&player);
        } else {
            printf("Unknown command! Type 'help' for a list of commands.\n");
        }
    }

    return 0;
}

void setupDungeon(Room dungeon[], int roomCount) {
    strcpy(dungeon[0].description, "Room 0: A dimly lit room with cobwebs in the corners.");
    dungeon[0].hasTreasure = 1; // Room 0 has treasure

    strcpy(dungeon[1].description, "Room 1: A narrow passage with a faint glimmer of light ahead.");
    dungeon[1].hasTreasure = 0; // No treasure

    strcpy(dungeon[2].description, "Room 2: A cavernous space echoing with strange sounds.");
    dungeon[2].hasTreasure = 1; // Room 2 has treasure

    strcpy(dungeon[3].description, "Room 3: An ancient chamber with markings on the walls.");
    dungeon[3].hasTreasure = 0; // No treasure

    strcpy(dungeon[4].description, "Room 4: The exit of the dungeon! You can feel the fresh air.");
    dungeon[4].hasTreasure = 1; // Room 4 has treasure
}

void displayRoom(Room *currentRoom) {
    printf("%s\n", currentRoom->description);
    if (currentRoom->hasTreasure) {
        printf("You sense that there might be treasures here!\n");
    }
}

void getInput(char *input) {
    printf("> ");
    fgets(input, 30, stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character
}

void moveToRoom(Room *currentRoom, int *currentRoomIdx, int newRoomIdx) {
    printf("Moving to room %d...\n", newRoomIdx);
    *currentRoomIdx = newRoomIdx;
}

void collectTreasure(Room *currentRoom, Player *player) {
    if (currentRoom->hasTreasure) {
        if (player->itemCount < MAX_INVENTORY) {
            sprintf(player->inventory[player->itemCount], "Treasure from room %d", (*currentRoom).hasTreasure);
            player->itemCount++;
            currentRoom->hasTreasure = 0; // Treasure collected
            printf("You collected a treasure!\n");
        } else {
            printf("Your inventory is full! Unable to collect treasure.\n");
        }
    } else {
        printf("There's no treasure to collect here!\n");
    }
}

void printInventory(Player *player) {
    if (player->itemCount == 0) {
        printf("Your inventory is empty.\n");
    } else {
        printf("Inventory:\n");
        for (int i = 0; i < player->itemCount; i++) {
            printf("- %s\n", player->inventory[i]);
        }
    }
}