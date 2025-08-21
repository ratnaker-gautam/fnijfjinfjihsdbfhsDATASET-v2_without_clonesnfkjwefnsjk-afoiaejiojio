//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_ROOMS 5

typedef struct {
    char name[30];
    int collected;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
} Game;

void initRooms(Game *game) {
    // Room 1 - Entrance
    strcpy(game->rooms[0].description, "You are in a dimly lit entrance of the castle.");
    game->rooms[0].itemCount = 1; 
    strcpy(game->rooms[0].items[0].name, "Torch");
    game->rooms[0].items[0].collected = 0;

    // Room 2 - Hallway
    strcpy(game->rooms[1].description, "You are in a long, creepy hallway.");
    game->rooms[1].itemCount = 1; 
    strcpy(game->rooms[1].items[0].name, "Key");
    game->rooms[1].items[0].collected = 0;

    // Room 3 - Library
    strcpy(game->rooms[2].description, "You are surrounded by old books and cobwebs.");
    game->rooms[2].itemCount = 1; 
    strcpy(game->rooms[2].items[0].name, "Book of Spells");
    game->rooms[2].items[0].collected = 0;

    // Room 4 - Throne Room
    strcpy(game->rooms[3].description, "You are in an opulent throne room, but it feels eerie.");
    game->rooms[3].itemCount = 0; 

    // Room 5 - Secret Chamber
    strcpy(game->rooms[4].description, "You found a secret chamber filled with treasure!");
    game->rooms[4].itemCount = 0; 
}

void printCurrentRoom(Game *game) {
    printf("\n%s\n", game->rooms[game->currentRoom].description);
    if (game->rooms[game->currentRoom].itemCount > 0) {
        printf("Items in this room:\n");
        for (int i = 0; i < game->rooms[game->currentRoom].itemCount; i++) {
            if (!game->rooms[game->currentRoom].items[i].collected) {
                printf("- %s\n", game->rooms[game->currentRoom].items[i].name);
            }
        }
    }
}

void collectItem(Game *game, const char *itemName) {
    for (int i = 0; i < game->rooms[game->currentRoom].itemCount; i++) {
        if (strcmp(game->rooms[game->currentRoom].items[i].name, itemName) == 0 && 
            !game->rooms[game->currentRoom].items[i].collected) {
            game->rooms[game->currentRoom].items[i].collected = 1;
            printf("You have collected the %s!\n", itemName);
            return;
        }
    }
    printf("There is no such item in this room.\n");
}

void moveRoom(Game *game, int newRoom) {
    if (newRoom < 0 || newRoom >= MAX_ROOMS) {
        printf("You can't go that way!\n");
    } else {
        game->currentRoom = newRoom;
        printCurrentRoom(game);
    }
}

int main() {
    Game game;
    game.currentRoom = 0;  // Starting at the entrance
    initRooms(&game);

    char command[50];
    printCurrentRoom(&game);

    while (1) {
        printf("\nWhat would you like to do? (move, collect, quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline

        if (strcmp(command, "quit") == 0) {
            printf("Thank you for playing!\n");
            break;
        } else if (strcmp(command, "move 1") == 0) {
            moveRoom(&game, 1);
        } else if (strcmp(command, "move 2") == 0) {
            moveRoom(&game, 2);
        } else if (strcmp(command, "move 3") == 0) {
            moveRoom(&game, 3);
        } else if (strcmp(command, "move 4") == 0) {
            moveRoom(&game, 4);
        } else if (strncmp(command, "collect ", 8) == 0) {
            collectItem(&game, command + 8);
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}