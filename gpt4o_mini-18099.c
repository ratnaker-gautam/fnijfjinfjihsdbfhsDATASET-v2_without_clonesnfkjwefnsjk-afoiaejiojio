//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_ROOMS 5
#define MAX_ACTION_LENGTH 50

// Room structure
typedef struct {
    char name[50];
    char description[200];
    char item[50];
    int isHaunted; // 1 for haunted, 0 for not haunted
} Room;

// Game state
typedef struct {
    Room rooms[NUM_ROOMS];
    int currentRoom;
    int playerAlive;
} GameState;

// Function prototypes
void initializeRooms(GameState *game);
void displayCurrentRoom(GameState *game);
void *monitorPlayer(void *arg);
void performAction(GameState *game, const char *action);

int main() {
    GameState game;
    pthread_t monitorThread;

    // Initialize random seed
    srand(time(NULL));

    // Set up rooms and initial game state
    initializeRooms(&game);
    game.currentRoom = 0;
    game.playerAlive = 1;

    // Create thread to monitor player status
    pthread_create(&monitorThread, NULL, monitorPlayer, (void *)&game);

    // Main game loop
    char action[MAX_ACTION_LENGTH];
    while (game.playerAlive) {
        displayCurrentRoom(&game);
        printf("What do you want to do? (explore, look, take) ");
        fgets(action, MAX_ACTION_LENGTH, stdin);
        action[strcspn(action, "\n")] = 0; // Remove trailing newline
        performAction(&game, action);
    }

    pthread_join(monitorThread, NULL);
    printf("Game over! Thanks for playing.\n");
    return 0;
}

// Initialize the rooms with their descriptions and items
void initializeRooms(GameState *game) {
    strcpy(game->rooms[0].name, "The Dark Hallway");
    strcpy(game->rooms[0].description, "A long, dark hallway that seems never-ending.");
    strcpy(game->rooms[0].item, "A dusty old lantern");
    game->rooms[0].isHaunted = rand() % 2;

    strcpy(game->rooms[1].name, "The Creepy Kitchen");
    strcpy(game->rooms[1].description, "A kitchen filled with old cookware and eerie shadows.");
    strcpy(game->rooms[1].item, "A rusty knife");
    game->rooms[1].isHaunted = rand() % 2;

    strcpy(game->rooms[2].name, "The Spooky Living Room");
    strcpy(game->rooms[2].description, "A living room where the furniture seems to move on its own.");
    strcpy(game->rooms[2].item, "An old portrait");
    game->rooms[2].isHaunted = rand() % 2;

    strcpy(game->rooms[3].name, "The Haunted Bedroom");
    strcpy(game->rooms[3].description, "A bedroom that feels cold no matter the weather.");
    strcpy(game->rooms[3].item, "A cursed doll");
    game->rooms[3].isHaunted = rand() % 2;

    strcpy(game->rooms[4].name, "The Forgotten Basement");
    strcpy(game->rooms[4].description, "A dark, damp basement full of old boxes.");
    strcpy(game->rooms[4].item, "A mysterious box");
    game->rooms[4].isHaunted = rand() % 2;
}

// Display the current room's details
void displayCurrentRoom(GameState *game) {
    Room *room = &game->rooms[game->currentRoom];
    printf("\nYou are in %s\n", room->name);
    printf("%s\n", room->description);
    if (room->isHaunted) {
        printf("You feel a chill in the air... Something is watching you!\n");
    }
    printf("You see: %s\n", room->item);
}

// Thread function to monitor player status
void *monitorPlayer(void *arg) {
    GameState *game = (GameState *)arg;
    while (game->playerAlive) {
        sleep(10); // Check every 10 seconds
        if (game->rooms[game->currentRoom].isHaunted) {
            printf("A ghost appears! You feel faint...\n");
            printf("You have been caught by the ghost!\n");
            game->playerAlive = 0; // Player is not alive anymore
        }
    }
    return NULL;
}

// Process the action taken by the player
void performAction(GameState *game, const char *action) {
    if (strcmp(action, "explore") == 0) {
        game->currentRoom = (game->currentRoom + 1) % NUM_ROOMS;
        printf("You move to the next room...\n");
    } else if (strcmp(action, "look") == 0) {
        printf("You take a closer look at your surroundings...\n");
        if (game->rooms[game->currentRoom].isHaunted) {
            printf("You see flickering shadows cast around the room.\n");
        }
    } else if (strcmp(action, "take") == 0) {
        printf("You inspect the item: %s\n", game->rooms[game->currentRoom].item);
        printf("You never know what could happen when you take something!\n");
    } else {
        printf("Invalid action! Please choose 'explore', 'look', or 'take'.\n");
    }
}