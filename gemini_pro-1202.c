//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

// Define the player's stats
struct Player {
    char name[20];
    int health;
    int attack;
    int defense;
};

// Define the game world
struct World {
    char *name;
    char *description;
    struct Room *rooms;
};

// Define a room in the game world
struct Room {
    char *name;
    char *description;
    struct Item *items;
    struct Room *north;
    struct Room *south;
    struct Room *east;
    struct Room *west;
};

// Define an item in the game world
struct Item {
    char *name;
    char *description;
    int value;
};

// Define the game state
struct GameState {
    struct Player player;
    struct World world;
    struct Room *currentRoom;
};

// Create a new player
struct Player createPlayer() {
    struct Player player;

    printf("What is your name? ");
    scanf("%s", player.name);

    player.health = 100;
    player.attack = 10;
    player.defense = 10;

    return player;
}

// Create a new world
struct World createWorld() {
    struct World world;

    world.name = "The World of Adventure";
    world.description = "A vast and dangerous world, filled with monsters and treasure.";

    // Create the rooms in the world
    world.rooms = malloc(sizeof(struct Room) * 10);

    world.rooms[0].name = "The Forest";
    world.rooms[0].description = "A dark and mysterious forest, filled with trees and animals.";
    world.rooms[0].items = NULL;
    world.rooms[0].north = &world.rooms[1];
    world.rooms[0].south = NULL;
    world.rooms[0].east = NULL;
    world.rooms[0].west = NULL;

    world.rooms[1].name = "The Cave";
    world.rooms[1].description = "A dark and damp cave, filled with bats and spiders.";
    world.rooms[1].items = NULL;
    world.rooms[1].north = NULL;
    world.rooms[1].south = &world.rooms[0];
    world.rooms[1].east = NULL;
    world.rooms[1].west = NULL;

    return world;
}

// Create a new game state
struct GameState createGameState() {
    struct GameState gameState;

    gameState.player = createPlayer();
    gameState.world = createWorld();
    gameState.currentRoom = &gameState.world.rooms[0];

    return gameState;
}

// Print the game state
void printGameState(struct GameState gameState) {
    printf("Player: %s\n", gameState.player.name);
    printf("Health: %d\n", gameState.player.health);
    printf("Attack: %d\n", gameState.player.attack);
    printf("Defense: %d\n", gameState.player.defense);

    printf("World: %s\n", gameState.world.name);
    printf("Description: %s\n", gameState.world.description);

    printf("Current Room: %s\n", gameState.currentRoom->name);
    printf("Description: %s\n", gameState.currentRoom->description);

    if (gameState.currentRoom->items != NULL) {
        printf("Items:\n");
        for (int i = 0; i < 10; i++) {
            if (gameState.currentRoom->items[i].name != NULL) {
                printf("- %s\n", gameState.currentRoom->items[i].name);
            }
        }
    }

    if (gameState.currentRoom->north != NULL) {
        printf("North: %s\n", gameState.currentRoom->north->name);
    }

    if (gameState.currentRoom->south != NULL) {
        printf("South: %s\n", gameState.currentRoom->south->name);
    }

    if (gameState.currentRoom->east != NULL) {
        printf("East: %s\n", gameState.currentRoom->east->name);
    }

    if (gameState.currentRoom->west != NULL) {
        printf("West: %s\n", gameState.currentRoom->west->name);
    }
}

// Get the player's input
char *getPlayerInput() {
    char *input = malloc(100);

    scanf("%s", input);

    return input;
}

// Process the player's input
void processPlayerInput(struct GameState *gameState, char *input) {
    if (strcmp(input, "north") == 0) {
        if (gameState->currentRoom->north != NULL) {
            gameState->currentRoom = gameState->currentRoom->north;
        }
    } else if (strcmp(input, "south") == 0) {
        if (gameState->currentRoom->south != NULL) {
            gameState->currentRoom = gameState->currentRoom->south;
        }
    } else if (strcmp(input, "east") == 0) {
        if (gameState->currentRoom->east != NULL) {
            gameState->currentRoom = gameState->currentRoom->east;
        }
    } else if (strcmp(input, "west") == 0) {
        if (gameState->currentRoom->west != NULL) {
            gameState->currentRoom = gameState->currentRoom->west;
        }
    } else if (strcmp(input, "look") == 0) {
        printGameState(*gameState);
    } else if (strcmp(input, "quit") == 0) {
        exit(0);
    } else {
        printf("Invalid input.\n");
    }
}

// Main game loop
int main() {
    struct GameState gameState = createGameState();

    while (1) {
        printGameState(gameState);
        char *input = getPlayerInput();
        processPlayerInput(&gameState, input);
    }

    return 0;
}