//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    char description[256];
    int hasGhost;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
    int playerHealth;
} Game;

void initializeRooms(Game *game) {
    strcpy(game->rooms[0].name, "Entry Hall");
    strcpy(game->rooms[0].description, "You stand in a grand entry hall. Cobwebs hang from the chandelier above.");
    game->rooms[0].hasGhost = 1;

    strcpy(game->rooms[1].name, "Library");
    strcpy(game->rooms[1].description, "Rows of ancient books line the walls. A ghostly silhouette hovers nearby.");
    game->rooms[1].hasGhost = 1;

    strcpy(game->rooms[2].name, "Dining Room");
    strcpy(game->rooms[2].description, "A long table stretches across the room, set for a feast long abandoned.");
    game->rooms[2].hasGhost = 0;

    strcpy(game->rooms[3].name, "Kitchen");
    strcpy(game->rooms[3].description, "The kitchen is filled with rusty pots and eerie sounds echoing from the pantry.");
    game->rooms[3].hasGhost = 1;

    strcpy(game->rooms[4].name, "Attic");
    strcpy(game->rooms[4].description, "The attic is dark and dusty. You can hear whispers in the corners.");
    game->rooms[4].hasGhost = 1;

    // Additional rooms can be initialized similarly...

    game->currentRoom = 0;
    game->playerHealth = 100;
}

void displayCurrentRoom(const Game *game) {
    printf("\nYou are in: %s\n", game->rooms[game->currentRoom].name);
    printf("Description: %s\n", game->rooms[game->currentRoom].description);
    if (game->rooms[game->currentRoom].hasGhost) {
        printf("A chilling presence lurks nearby...\n");
    }
    printf("Your health: %d\n", game->playerHealth);
}

void moveRoom(Game *game) {
    int choice;
    printf("\nWhere would you like to go?\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strlen(game->rooms[i].name) > 0) {
            printf("%d. %s\n", i + 1, game->rooms[i].name);
        }
    }
    printf("Choose a room (1-%d): ", MAX_ROOMS);
    scanf("%d", &choice);
    
    if (choice >= 1 && choice <= MAX_ROOMS && strlen(game->rooms[choice - 1].name) > 0) {
        game->currentRoom = choice - 1;
        if (game->rooms[game->currentRoom].hasGhost) {
            game->playerHealth -= 10;
            printf("You encountered a ghost! You lost 10 health.\n");
        }
    } else {
        printf("Invalid room selection. Try again.\n");
    }
}

int main() {
    Game game;
    char command[20];

    srand(time(0));
    initializeRooms(&game);

    printf("Welcome to the Haunted House Simulator!\n");
    while (game.playerHealth > 0) {
        displayCurrentRoom(&game);
        printf("What would you like to do? (move/quit): ");
        scanf("%s", command);
        
        if (strcmp(command, "move") == 0) {
            moveRoom(&game);
        } else if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing! Goodbye.\n");
            break;
        } else {
            printf("Invalid command. Try 'move' or 'quit'.\n");
        }
    }

    if (game.playerHealth <= 0) {
        printf("You have succumbed to the horrors of the haunted house.\n");
    }

    return 0;
}