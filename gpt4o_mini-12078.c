//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ITEMS 5
#define MAX_CHOICE 3

typedef struct {
    char name[30];
    char description[100];
    int hasItem;
} Room;

typedef struct {
    char name[30];
    char effect[100];
} Item;

typedef struct {
    Room rooms[MAX_ROOMS];
    Item items[MAX_ITEMS];
    int currentRoom;
    int inventory[MAX_ITEMS];
    int itemCount;
} GameState;

void initializeGame(GameState *game) {
    strcpy(game->rooms[0].name, "Entrance");
    strcpy(game->rooms[0].description, "You stand at the entrance of the haunted house. Shadows flicker around you.");
    game->rooms[0].hasItem = 0;

    strcpy(game->rooms[1].name, "Living Room");
    strcpy(game->rooms[1].description, "The living room is dimly lit, full of cobwebs and dusty furniture.");
    game->rooms[1].hasItem = 1;

    strcpy(game->rooms[2].name, "Dining Hall");
    strcpy(game->rooms[2].description, "The dining hall has an eerie atmosphere. You hear whispering voices.");
    game->rooms[2].hasItem = 1;

    strcpy(game->rooms[3].name, "Kitchen");
    strcpy(game->rooms[3].description, "The kitchen is cold, with an old spirit stove dimmed long ago.");
    game->rooms[3].hasItem = 0;

    strcpy(game->rooms[4].name, "Master Bedroom");
    strcpy(game->rooms[4].description, "The master bedroom has a large bed covered in a dusty sheet.");
    game->rooms[4].hasItem = 1;

    strcpy(game->items[0].name, "Ghostly Key");
    strcpy(game->items[0].effect, "This key opens the door to the spooky attic.");

    strcpy(game->items[1].name, "Cursed Mirror");
    strcpy(game->items[1].effect, "You can see things that are not meant for the living.");

    strcpy(game->items[2].name, "Old Photograph");
    strcpy(game->items[2].effect, "A glimpse of the house's tragic past.");

    strcpy(game->items[3].name, "Spell Book");
    strcpy(game->items[3].effect, "A book containing spells to ward off spirits.");

    strcpy(game->items[4].name, "Lantern");
    strcpy(game->items[4].effect, "Light that helps you see in the dark, musty corners.");

    game->currentRoom = 0;
    game->itemCount = 0;
}

void displayRoom(GameState *game) {
    Room *r = &game->rooms[game->currentRoom];
    printf("\nYou are in the %s.\n", r->name);
    printf("%s\n", r->description);
    if (r->hasItem) {
        printf("There is something shiny here!\n");
    }
}

void pickItem(GameState *game) {
    Room *r = &game->rooms[game->currentRoom];
    if (r->hasItem && game->itemCount < MAX_ITEMS) {
        printf("You picked up: %s\n", game->items[game->itemCount].name);
        r->hasItem = 0;
        game->inventory[game->itemCount++] = game->currentRoom;
    } else {
        printf("There's nothing to pick up here.\n");
    }
}

void showInventory(GameState *game) {
    printf("\nYour Inventory:\n");
    for (int i = 0; i < game->itemCount; i++) {
        printf("- %s\n", game->items[game->inventory[i]].name);
    }
}

void changeRoom(GameState *game, int direction) {
    if (direction < 0 || direction >= MAX_ROOMS) {
        printf("You can't go that way.\n");
        return;
    }
    game->currentRoom = direction;
}

void displayChoices() {
    printf("\nChoose your action:\n");
    printf("1. Look around\n");
    printf("2. Pick up the item\n");
    printf("3. Check inventory\n");
}

int main() {
    srand(time(NULL));
    GameState game;
    initializeGame(&game);

    int choice = 0;
    while (1) {
        displayRoom(&game);
        displayChoices();
        printf("Enter your choice (1-3): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("You take a moment to observe your surroundings...\n");
                break;
            case 2:
                pickItem(&game);
                break;
            case 3:
                showInventory(&game);
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }

        int move;
        printf("Do you want to move to the next room? (1 for Yes, 0 for No): ");
        scanf("%d", &move);
        if (move == 1) {
            int nextRoom = rand() % MAX_ROOMS;
            changeRoom(&game, nextRoom);
        } else {
            printf("You decided to stay in the current room.\n");
        }

        printf("\n");
    }

    return 0;
}