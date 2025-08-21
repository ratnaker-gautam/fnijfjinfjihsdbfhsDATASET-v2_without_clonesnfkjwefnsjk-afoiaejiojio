//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_ITEMS 5

typedef struct {
    char name[30];
    int isCollectible;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int itemCount;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
    int collectedItems;
} GameState;

void initializeGame(GameState *game) {
    // Initialize rooms and items
    strcpy(game->rooms[0].description, "You are in a dark foyer. Shadows dance across the walls.");
    game->rooms[0].itemCount = 1;
    strcpy(game->rooms[0].items[0].name, "Flashlight");
    game->rooms[0].items[0].isCollectible = 1;
    
    strcpy(game->rooms[1].description, "This is the kitchen. You smell something rotten.");
    game->rooms[1].itemCount = 1;
    strcpy(game->rooms[1].items[0].name, "Rotten Food");
    game->rooms[1].items[0].isCollectible = 0;

    strcpy(game->rooms[2].description, "You entered a dusty library filled with old books.");
    game->rooms[2].itemCount = 2;
    strcpy(game->rooms[2].items[0].name, "Old Book");
    game->rooms[2].items[0].isCollectible = 1;
    strcpy(game->rooms[2].items[1].name, "Ghost's Diary");
    game->rooms[2].items[1].isCollectible = 1;

    strcpy(game->rooms[3].description, "You find yourself in a creepy basement, it's cold and damp.");
    game->rooms[3].itemCount = 0;

    strcpy(game->rooms[4].description, "This is an attic filled with old toys and cobwebs.");
    game->rooms[4].itemCount = 1;
    strcpy(game->rooms[4].items[0].name, "Broken Doll");
    game->rooms[4].items[0].isCollectible = 1;

    game->currentRoom = 0;
    game->collectedItems = 0;
}

void displayRoom(GameState *game) {
    printf("%s\n", game->rooms[game->currentRoom].description);
    if (game->rooms[game->currentRoom].itemCount > 0) {
        printf("Items in this room:\n");
        for (int i = 0; i < game->rooms[game->currentRoom].itemCount; i++) {
            printf(" - %s\n", game->rooms[game->currentRoom].items[i].name);
        }
    } else {
        printf("There are no items in this room.\n");
    }
}

void collectItem(GameState *game, int itemIndex) {
    Item *item = &game->rooms[game->currentRoom].items[itemIndex];
    if (item->isCollectible) {
        printf("You collected: %s\n", item->name);
        game->collectedItems++;
        item->isCollectible = 0; // mark the item as collected
    } else {
        printf("You cannot collect the %s.\n", item->name);
    }
}

void moveRoom(GameState *game, int newRoom) {
    if (newRoom >= 0 && newRoom < MAX_ROOMS) {
        game->currentRoom = newRoom;
        printf("You move to the next room...\n");
    } else {
        printf("You can't go that way.\n");
    }
}

void randomEvent() {
    int event = rand() % 3; // Generate a random number to determine the event
    switch (event) {
        case 0:
            printf("You hear a sinister laugh echoing through the room...\n");
            break;
        case 1:
            printf("A cold breeze passes through you, sending shivers down your spine.\n");
            break;
        case 2:
            printf("A ghostly figure briefly appears before vanishing...\n");
            break;
    }
}

int main() {
    GameState game;
    initializeGame(&game);
    
    srand(time(0)); // Seed the random number generator
    
    char command[50];
    
    printf("Welcome to the Haunted House Simulator!\n");
    
    while (1) {
        displayRoom(&game);
        if (game.collectedItems == 3) {
            printf("You've collected enough items! You escape the haunted house. Victory in your grasp!\n");
            break;
        }
        printf("Enter a command (collect <item>, move <room>, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character
        
        if (strncmp(command, "collect", 7) == 0) {
            int itemIndex = atoi(&command[8]) - 1; // Get item index from command
            if (itemIndex >= 0 && itemIndex < game.rooms[game.currentRoom].itemCount) {
                collectItem(&game, itemIndex);
            } else {
                printf("Invalid item selection.\n");
            }
        } else if (strncmp(command, "move", 4) == 0) {
            int newRoom = atoi(&command[5]);
            moveRoom(&game, newRoom - 1); // move user to specific room (1-indexed)
            randomEvent(); // Trigger random event after moving
        } else if (strcmp(command, "exit") == 0) {
            printf("You have exited the Haunted House. Game Over!\n");
            break;
        } else {
            printf("Unknown command!\n");
        }
    }
    
    return 0;
}