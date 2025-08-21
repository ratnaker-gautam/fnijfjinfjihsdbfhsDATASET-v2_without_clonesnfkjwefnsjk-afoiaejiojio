//GPT-4o-mini DATASET v1.0 Category: Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 3

typedef struct {
    char name[30];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int numItems;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
} Game;

void initGame(Game *game) {
    strcpy(game->rooms[0].description, "You are in a dark hallway. There are doors to the east and west.");
    strcpy(game->rooms[1].description, "You've entered a spooky living room. There is an old book here.");
    strcpy(game->rooms[2].description, "This is the kitchen. You can smell something strange. There is a knife here.");
    strcpy(game->rooms[3].description, "You are in a dusty bedroom. A ghost is floating here!");
    strcpy(game->rooms[4].description, "You are in the attic. There is a treasure chest here.");

    strcpy(game->rooms[0].items[0].name, "Lantern");
    game->rooms[0].numItems = 1;

    strcpy(game->rooms[1].items[0].name, "Book");
    game->rooms[1].numItems = 1;

    strcpy(game->rooms[2].items[0].name, "Knife");
    game->rooms[2].numItems = 1;

    strcpy(game->rooms[3].items[0].name, "Ghost");
    game->rooms[3].numItems = 1;

    strcpy(game->rooms[4].items[0].name, "Treasure");
    game->rooms[4].numItems = 1;

    game->currentRoom = 0;
}

void displayRoom(Game *game) {
    printf("\n%s\n", game->rooms[game->currentRoom].description);
    if (game->rooms[game->currentRoom].numItems > 0) {
        printf("Items in the room:\n");
        for (int i = 0; i < game->rooms[game->currentRoom].numItems; i++) {
            printf("- %s\n", game->rooms[game->currentRoom].items[i].name);
        }
    } else {
        printf("There are no items in this room.\n");
    }
}

void moveRoom(Game *game, const char *direction) {
    if (game->currentRoom == 0 && strcmp(direction, "east") == 0) {
        game->currentRoom = 1;
    } else if (game->currentRoom == 1 && strcmp(direction, "west") == 0) {
        game->currentRoom = 0;
    } else if (game->currentRoom == 1 && strcmp(direction, "east") == 0) {
        game->currentRoom = 2;
    } else if (game->currentRoom == 2 && strcmp(direction, "west") == 0) {
        game->currentRoom = 1;
    } else if (game->currentRoom == 2 && strcmp(direction, "east") == 0) {
        game->currentRoom = 3;
    } else if (game->currentRoom == 3 && strcmp(direction, "west") == 0) {
        game->currentRoom = 2;
    } else if (game->currentRoom == 3 && strcmp(direction, "east") == 0) {
        game->currentRoom = 4;
    } else if (game->currentRoom == 4 && strcmp(direction, "west") == 0) {
        game->currentRoom = 3;
    } else {
        printf("You can't go that way!\n");
    }
}

void collectItem(Game *game, const char *itemName) {
    for (int i = 0; i < game->rooms[game->currentRoom].numItems; i++) {
        if (strcmp(game->rooms[game->currentRoom].items[i].name, itemName) == 0) {
            game->rooms[game->currentRoom].items[i].collected = 1;
            printf("You have collected: %s\n", itemName);
            game->rooms[game->currentRoom].numItems--;
            for (int j = i; j < game->rooms[game->currentRoom].numItems; j++) {
                game->rooms[game->currentRoom].items[j] = game->rooms[game->currentRoom].items[j + 1];
            }
            return;
        }
    }
    printf("Item not found in this room.\n");
}

int main() {
    Game game;
    initGame(&game);
    
    char command[30];
    while (1) {
        displayRoom(&game);
        printf("What would you like to do? (move east/west, collect [item], or quit)\n");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else if (strncmp(command, "move", 4) == 0) {
            moveRoom(&game, command + 5);
        } else if (strncmp(command, "collect ", 8) == 0) {
            collectItem(&game, command + 8);
        } else {
            printf("Unknown command!\n");
        }
    }
    
    return 0;
}