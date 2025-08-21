//GPT-4o-mini DATASET v1.0 Category: Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROOM_COUNT 5
#define ITEM_COUNT 3
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int isFriendly;
} NPC;

typedef struct {
    char description[100];
    NPC *npc;
    int loot;
} Room;

void initializeRooms(Room *rooms) {
    strcpy(rooms[0].description, "You are in a dark, damp cave. There are paths to the north and east.");
    rooms[0].npc = NULL; // No NPC
    rooms[0].loot = 5;   // Treasure

    strcpy(rooms[1].description, "You are in a sunlit forest clearing. An old man is here.");
    rooms[1].npc = (NPC *)malloc(sizeof(NPC));
    strcpy(rooms[1].npc->name, "Old Man");
    rooms[1].npc->isFriendly = 1; // Friendly NPC
    rooms[1].loot = 0;

    strcpy(rooms[2].description, "You are in a cursed tomb. A ghost lurks in the shadows.");
    rooms[2].npc = (NPC *)malloc(sizeof(NPC));
    strcpy(rooms[2].npc->name, "Ghost");
    rooms[2].npc->isFriendly = 0; // Hostile NPC
    rooms[2].loot = 3;

    strcpy(rooms[3].description, "You are in an abandoned library. You can hear whispers.");
    rooms[3].npc = NULL; // No NPC
    rooms[3].loot = 7;

    strcpy(rooms[4].description, "You are on a mystical bridge that glows with magic.");
    rooms[4].npc = (NPC *)malloc(sizeof(NPC));
    strcpy(rooms[4].npc->name, "Magic Guardian");
    rooms[4].npc->isFriendly = 1; // Friendly NPC
    rooms[4].loot = 10;
}

void cleanUpRooms(Room *rooms) {
    for (int i = 0; i < ROOM_COUNT; i++) {
        if (rooms[i].npc != NULL) {
            free(rooms[i].npc);
        }
    }
}

void displayRoomInfo(Room *currentRoom, int *loot) {
    printf("%s\n", currentRoom->description);
    *loot += currentRoom->loot;
    printf("You found %d loot! Total loot: %d\n", currentRoom->loot, *loot);
    if (currentRoom->npc != NULL) {
        printf("You encounter: %s\n", currentRoom->npc->name);
        if (currentRoom->npc->isFriendly) {
            printf("The NPC is friendly!\n");
        } else {
            printf("The NPC is hostile! Prepare to fight!\n");
        }
    }
}

void gameLoop() {
    Room rooms[ROOM_COUNT];
    initializeRooms(rooms);
    
    int currentRoomIndex = 0;
    int loot = 0;
    char command[20];
    
    while (1) {
        displayRoomInfo(&rooms[currentRoomIndex], &loot);
        
        printf("Enter 'north', 'east', or 'exit': ");
        scanf("%s", command);
        
        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "north") == 0 && currentRoomIndex < ROOM_COUNT - 1) {
            currentRoomIndex++;
        } else if (strcmp(command, "east") == 0 && currentRoomIndex > 0) {
            currentRoomIndex--;
        } else {
            printf("You can't go that way!\n");
        }
    }

    cleanUpRooms(rooms);
    printf("Thank you for playing! Your total loot: %d\n", loot);
}

int main() {
    srand(time(NULL));
    gameLoop();
    return 0;
}