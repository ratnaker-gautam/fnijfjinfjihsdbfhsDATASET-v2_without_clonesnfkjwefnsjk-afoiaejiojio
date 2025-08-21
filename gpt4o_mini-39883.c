//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_ROOM 5
#define MAX_ITEMS 5
#define MAX_ACTION 3

typedef struct {
    char name[30];
    char description[100];
    int visited;
} Room;

typedef struct {
    char name[30];
    char description[100];
} Item;

typedef struct {
    Room rooms[MAX_ROOM];
    Item *items[MAX_ROOM][MAX_ITEMS];
    int current_room;
} Game;

void initializeGame(Game *game) {
    strcpy(game->rooms[0].name, "Living Room");
    strcpy(game->rooms[0].description, "A dimly lit room with creaky wooden floors.");
    game->rooms[0].visited = 0;

    strcpy(game->rooms[1].name, "Kitchen");
    strcpy(game->rooms[1].description, "This room has an eerie feel, and the dishes are unwashed.");
    game->rooms[1].visited = 0;

    strcpy(game->rooms[2].name, "Attic");
    strcpy(game->rooms[2].description, "Dusty and dark, filled with old furniture.");
    game->rooms[2].visited = 0;

    strcpy(game->rooms[3].name, "Basement");
    strcpy(game->rooms[3].description, "A cold and damp place; you hear whispers.");
    game->rooms[3].visited = 0;

    strcpy(game->rooms[4].name, "Bedroom");
    strcpy(game->rooms[4].description, "The sheets are rumpled, as if someone was just there.");
    game->rooms[4].visited = 0;

    game->current_room = 0;

    // Initialize some items, can be expanded
    game->items[0][0] = (Item *)malloc(sizeof(Item));
    strcpy(game->items[0][0]->name, "Flashlight");
    strcpy(game->items[0][0]->description, "A battery-operated flashlight that flickers.");

    game->items[1][0] = (Item *)malloc(sizeof(Item));
    strcpy(game->items[1][0]->name, "Knife");
    strcpy(game->items[1][0]->description, "A rusty kitchen knife.");

    game->items[2][0] = (Item *)malloc(sizeof(Item));
    strcpy(game->items[2][0]->name, "Old Doll");
    strcpy(game->items[2][0]->description, "An unsettling porcelain doll.");

    game->items[3][0] = (Item *)malloc(sizeof(Item));
    strcpy(game->items[3][0]->name, "Chains");
    strcpy(game->items[3][0]->description, "Heavy chains that rattle in the dark.");

    game->items[4][0] = (Item *)malloc(sizeof(Item));
    strcpy(game->items[4][0]->name, "Diary");
    strcpy(game->items[4][0]->description, "An old diary with strange entries.");
}

void describeRoom(Game *game) {
    Room *current = &game->rooms[game->current_room];
    if (current->visited == 0) {
        printf("You enter the %s.\n", current->name);
        printf("%s\n", current->description);
        current->visited = 1;
    } else {
        printf("You are back in the %s.\n", current->name);
    }

    printf("Items found here:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (game->items[game->current_room][i] != NULL) {
            printf("- %s: %s\n", game->items[game->current_room][i]->name, game->items[game->current_room][i]->description);
        }
    }
}

void changeRoom(Game *game, int new_room) {
    if (new_room >= 0 && new_room < MAX_ROOM) {
        game->current_room = new_room;
        describeRoom(game);
    } else {
        printf("You can't go that way.\n");
    }
}

void freeMemory(Game *game) {
    for (int i = 0; i < MAX_ROOM; i++) {
        free(game->items[i][0]);
    }
}

int main() {
    Game game;
    initializeGame(&game);
    describeRoom(&game);

    char command[30];

    while (1) {
        printf("What will you do? (explore, exit, move <room name>)\n");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';  // remove newline

        if (strncmp(command, "move ", 5) == 0) {
            if (strcmp(command + 5, "Living Room") == 0) {
                changeRoom(&game, 0);
            } else if (strcmp(command + 5, "Kitchen") == 0) {
                changeRoom(&game, 1);
            } else if (strcmp(command + 5, "Attic") == 0) {
                changeRoom(&game, 2);
            } else if (strcmp(command + 5, "Basement") == 0) {
                changeRoom(&game, 3);
            } else if (strcmp(command + 5, "Bedroom") == 0) {
                changeRoom(&game, 4);
            } else {
                printf("I don’t recognize that room.\n");
            }
        } else if (strcmp(command, "explore") == 0) {
            printf("You explore the room more thoroughly.\n");
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Until next time...\n");
            break;
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    freeMemory(&game);
    return 0;
}