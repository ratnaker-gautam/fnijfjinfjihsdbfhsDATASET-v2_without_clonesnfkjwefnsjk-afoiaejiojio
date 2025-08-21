//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOM_NAME 50
#define MAX_ITEMS 5
#define MAX_ROOMS 5

typedef struct {
    char name[MAX_ROOM_NAME];
    char item[MAX_ITEMS][MAX_ROOM_NAME];
    int itemCount;
    char description[150];
    int isVisited;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoomIndex;
} Game;

void initializeGame(Game *game) {
    strcpy(game->rooms[0].name, "Entrance Hall");
    game->rooms[0].itemCount = 1;
    strcpy(game->rooms[0].item[0], "Key");
    strcpy(game->rooms[0].description, "You are standing in the entrance hall of a mysterious castle.");
    game->rooms[0].isVisited = 0;

    strcpy(game->rooms[1].name, "Library");
    game->rooms[1].itemCount = 1;
    strcpy(game->rooms[1].item[0], "Book of Secrets");
    strcpy(game->rooms[1].description, "You are in a dimly lit library filled with ancient books.");
    game->rooms[1].isVisited = 0;

    strcpy(game->rooms[2].name, "Dungeon");
    game->rooms[2].itemCount = 2;
    strcpy(game->rooms[2].item[0], "Treasure Chest");
    strcpy(game->rooms[2].item[1], "Potion");
    strcpy(game->rooms[2].description, "You are in a dark and damp dungeon.");
    game->rooms[2].isVisited = 0;

    strcpy(game->rooms[3].name, "Dining Room");
    game->rooms[3].itemCount = 0;
    strcpy(game->rooms[3].description, "You are in an opulent dining room, with a long table laid for a feast.");
    game->rooms[3].isVisited = 0;

    strcpy(game->rooms[4].name, "Secret Chamber");
    game->rooms[4].itemCount = 1;
    strcpy(game->rooms[4].item[0], "Magic Wand");
    strcpy(game->rooms[4].description, "You have discovered a secret chamber filled with strange artifacts.");
    game->rooms[4].isVisited = 0;

    game->currentRoomIndex = 0; // Start in Entrance Hall
}

void displayCurrentRoom(Game *game) {
    Room *currentRoom = &game->rooms[game->currentRoomIndex];
    
    printf("\n=== %s ===\n", currentRoom->name);
    printf("%s\n", currentRoom->description);
    
    if (!currentRoom->isVisited) {
        printf("This room has hidden items:\n");
        for (int i = 0; i < currentRoom->itemCount; i++) {
            printf(" - %s\n", currentRoom->item[i]);
        }
        currentRoom->isVisited = 1; // Mark room as visited
    } else {
        printf("You have already visited this room.\n");
    }
}

int main() {
    Game game;
    char command[20];

    initializeGame(&game);

    while (1) {
        displayCurrentRoom(&game);
        printf("\nWhat would you like to do? (exit, go to Library, go to Dungeon, go to Dining Room, go to Secret Chamber)\n> ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        } else if (strcmp(command, "go") == 0) {
            char roomName[MAX_ROOM_NAME];
            scanf("%s", roomName);
            if (strcmp(roomName, "Library") == 0) {
                game.currentRoomIndex = 1;
            } else if (strcmp(roomName, "Dungeon") == 0) {
                game.currentRoomIndex = 2;
            } else if (strcmp(roomName, "Dining") == 0) {
                game.currentRoomIndex = 3;
            } else if (strcmp(roomName, "Secret") == 0) {
                game.currentRoomIndex = 4;
            } else {
                printf("Invalid room name!\n");
            }
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}