//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_ROOMS 6
#define MAX_ITEMS 3

typedef struct {
    char name[50];
    char description[200];
    int isHaunted;
} Room;

typedef struct {
    char name[50];
    char description[200];
} Item;

typedef struct {
    Room rooms[NUM_ROOMS];
    Item items[MAX_ITEMS];
    int currentRoom;
} GameState;

void initializeRooms(GameState *game) {
    strcpy(game->rooms[0].name, "The Entrance Hall");
    strcpy(game->rooms[0].description, "A grand hall with towering ceilings, the air is chill.");
    game->rooms[0].isHaunted = 1;

    strcpy(game->rooms[1].name, "The Library");
    strcpy(game->rooms[1].description, "Shelves of dusty tomes line the walls, filled with ancient knowledge.");
    game->rooms[1].isHaunted = 0;

    strcpy(game->rooms[2].name, "The Dining Room");
    strcpy(game->rooms[2].description, "A long table covered in dust sprawls across the room.");
    game->rooms[2].isHaunted = 1;

    strcpy(game->rooms[3].name, "The Kitchen");
    strcpy(game->rooms[3].description, "The smell of rotten food lingers here. You feel a shiver down your spine.");
    game->rooms[3].isHaunted = 1;

    strcpy(game->rooms[4].name, "The Attic");
    strcpy(game->rooms[4].description, "A dark and cramped space, filled with cobwebs and forgotten memories.");
    game->rooms[4].isHaunted = 1;

    strcpy(game->rooms[5].name, "The Basement");
    strcpy(game->rooms[5].description, "Cold and damp, you can hear water dripping in the distance.");
    game->rooms[5].isHaunted = 1;
}

void displayRoomInfo(const GameState *game) {
    Room currentRoom = game->rooms[game->currentRoom];
    printf("You are in: %s\n", currentRoom.name);
    printf("%s\n", currentRoom.description);
    if (currentRoom.isHaunted) {
        printf("This room feels haunted...\n");
    }
}

void useItem(const char *itemName) {
    printf("You used the %s. No immediate effect... but it feels ominous.\n", itemName);
}

void processCommand(GameState *game, const char *command) {
    if (strcmp(command, "look") == 0) {
        displayRoomInfo(game);
    } else if (strncmp(command, "use ", 4) == 0) {
        useItem(command + 4);
    } else if (strcmp(command, "exit") == 0) {
        printf("Exiting the haunted house...\n");
        exit(0);
    } else {
        printf("Unknown command. Try 'look', 'use <item>', or 'exit'.\n");
    }
}

void playGame(GameState *game) {
    char command[100];

    while (1) {
        printf("\nEnter a command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove trailing newline
        processCommand(game, command);
    }
}

int main() {
    GameState game;
    game.currentRoom = 0;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("In the style of Sherlock Holmes, your keen observation will guide you.\n");

    initializeRooms(&game);
    playGame(&game);

    return 0;
}