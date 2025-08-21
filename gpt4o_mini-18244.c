//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5
#define ROOM_NAME_LENGTH 50
#define ITEM_NAME_LENGTH 20

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int isCollectable;
} Item;

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char description[256];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
} Game;

void initGame(Game *game) {
    // Initialize Room 0
    strcpy(game->rooms[0].name, "Forest");
    strcpy(game->rooms[0].description, "You are in a dark forest. There are trees all around.");
    strcpy(game->rooms[0].items[0].name, "Stick");
    game->rooms[0].items[0].isCollectable = 1;
    game->rooms[0].itemCount = 1;

    // Initialize Room 1
    strcpy(game->rooms[1].name, "Cave");
    strcpy(game->rooms[1].description, "You are in a damp cave. It's cold and dark.");
    strcpy(game->rooms[1].items[0].name, "Torch");
    game->rooms[1].items[0].isCollectable = 1;
    game->rooms[1].itemCount = 1;

    // Set starting room
    game->currentRoom = 0;
}

void displayCurrentRoom(Game *game) {
    Room *room = &game->rooms[game->currentRoom];
    printf("You are in: %s\n", room->name);
    printf("%s\n", room->description);
    if (room->itemCount > 0) {
        printf("You see: ");
        for (int i = 0; i < room->itemCount; i++) {
            printf("%s ", room->items[i].name);
        }
        printf("\n");
    }
}

void collectItem(Game *game, char *itemName) {
    Room *room = &game->rooms[game->currentRoom];
    for (int i = 0; i < room->itemCount; i++) {
        if (strcmp(room->items[i].name, itemName) == 0 && room->items[i].isCollectable) {
            printf("You collected: %s\n", room->items[i].name);
            room->items[i] = room->items[--room->itemCount]; // Remove item from room
            return;
        }
    }
    printf("Item '%s' is not here or cannot be collected.\n", itemName);
}

void moveToRoom(Game *game, int roomIndex) {
    if (roomIndex < 0 || roomIndex >= MAX_ROOMS) {
        printf("You can't go there!\n");
        return;
    }
    game->currentRoom = roomIndex;
    printf("You moved to: %s\n", game->rooms[roomIndex].name);
}

void gameLoop(Game *game) {
    char command[50];
    while (1) {
        displayCurrentRoom(game);
        printf("What do you want to do? (move/collect/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "exit", 4) == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strncmp(command, "collect ", 8) == 0) {
            collectItem(game, command + 8);
        } else if (strncmp(command, "move ", 5) == 0) {
            int roomIndex = atoi(command + 5);
            moveToRoom(game, roomIndex);
        } else {
            printf("Invalid command.\n");
        }
    }
}

int main() {
    Game game;
    initGame(&game);
    gameLoop(&game);
    return 0;
}