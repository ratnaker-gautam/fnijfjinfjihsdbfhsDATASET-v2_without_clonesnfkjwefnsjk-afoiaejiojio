//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_COMMAND_LENGTH 20

typedef struct Room {
    char *description;
    int hasGhost;
} Room;

typedef struct GameState {
    Room rooms[MAX_ROOMS];
    int currentRoom;
    int escaped;
} GameState;

void initializeRooms(GameState *gameState) {
    gameState->rooms[0].description = "You are in a dark foyer. Shadows flicker in the corner.";
    gameState->rooms[0].hasGhost = 0; // No ghost here

    gameState->rooms[1].description = "You've entered a dusty library filled with old books and whispers.";
    gameState->rooms[1].hasGhost = 1; // Ghost present

    gameState->rooms[2].description = "This is a creepy dining hall with cobwebs and a chilling breeze.";
    gameState->rooms[2].hasGhost = 1; // Ghost present

    gameState->rooms[3].description = "You've wandered into a cold cellar, and you can hear faint thumps.";
    gameState->rooms[3].hasGhost = 0; // No ghost here

    gameState->rooms[4].description = "A mysterious attic filled with old toys and eerie sounds.";
    gameState->rooms[4].hasGhost = 1; // Ghost present

    gameState->currentRoom = 0;
    gameState->escaped = 0;
}

void displayRoomDescription(GameState *gameState) {
    printf("%s\n", gameState->rooms[gameState->currentRoom].description);

    if (gameState->rooms[gameState->currentRoom].hasGhost) {
        printf("A ghost appears!\n");
    } else {
        printf("The room is empty...\n");
    }
}

void getUserInput(char *command) {
    printf("Enter command (next/exit): ");
    fgets(command, MAX_COMMAND_LENGTH, stdin);
    command[strcspn(command, "\n")] = 0; // Remove newline
}

void changeRoom(GameState *gameState) {
    if (gameState->currentRoom < MAX_ROOMS - 1) {
        gameState->currentRoom++;
    } else {
        printf("You've reached the last room!\n");
        gameState->escaped = 1;
    }
}

void escape(GameState *gameState) {
    if (gameState->escaped) {
        printf("Congratulations! You've escaped the haunted house!\n");
    } else {
        printf("There's still time to explore!\n");
    }
}

int main() {
    GameState gameState;
    char command[MAX_COMMAND_LENGTH];

    srand(time(NULL)); // Seed random number generator
    initializeRooms(&gameState);

    while (!gameState.escaped) {
        displayRoomDescription(&gameState);
        getUserInput(command);

        if (strcmp(command, "next") == 0) {
            changeRoom(&gameState);
        } else if (strcmp(command, "exit") == 0) {
            gameState.escaped = 1; // Set escape flag
        } else {
            printf("Unknown command! Try 'next' or 'exit'.\n");
        }
    }

    escape(&gameState);
    return 0;
}