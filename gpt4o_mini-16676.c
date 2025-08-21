//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_DESC_LENGTH 100

typedef struct {
    char name[MAX_DESC_LENGTH];
    char description[MAX_DESC_LENGTH];
} Item;

typedef struct {
    char name[MAX_DESC_LENGTH];
    char description[MAX_DESC_LENGTH];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

typedef struct {
    Room rooms[5];
    int current_room;
} GameState;

void initialize_game(GameState *game) {
    strcpy(game->rooms[0].name, "Living Room");
    strcpy(game->rooms[0].description, "A cozy living room with a fireplace and a sofa.");
    strcpy(game->rooms[0].items[0].name, "Book");
    strcpy(game->rooms[0].items[0].description, "A dusty old book filled with tales of adventure.");
    game->rooms[0].item_count = 1;

    strcpy(game->rooms[1].name, "Kitchen");
    strcpy(game->rooms[1].description, "A kitchen with a big stove and a table full of ingredients.");
    strcpy(game->rooms[1].items[0].name, "Knife");
    strcpy(game->rooms[1].items[0].description, "A sharp kitchen knife.");
    game->rooms[1].item_count = 1;

    strcpy(game->rooms[2].name, "Library");
    strcpy(game->rooms[2].description, "A quiet library filled with shelves of books.");
    strcpy(game->rooms[2].items[0].name, "Scroll");
    strcpy(game->rooms[2].items[0].description, "An ancient scroll containing secrets.");
    game->rooms[2].item_count = 1;

    strcpy(game->rooms[3].name, "Bedroom");
    strcpy(game->rooms[3].description, "A small bedroom with a bed and a closet.");
    strcpy(game->rooms[3].items[0].name, "Key");
    strcpy(game->rooms[3].items[0].description, "A rusty key to unlock mystery.");
    game->rooms[3].item_count = 1;

    strcpy(game->rooms[4].name, "Hallway");
    strcpy(game->rooms[4].description, "A long, dark hallway.");
    game->rooms[4].item_count = 0;

    game->current_room = 0; // Start in Living Room
}

void describe_current_room(GameState *game) {
    Room *room = &game->rooms[game->current_room];
    printf("\nYou are in the %s.\n", room->name);
    printf("%s\n", room->description);
    
    if (room->item_count > 0) {
        printf("You see the following items:\n");
        for (int i = 0; i < room->item_count; i++) {
            printf("- %s: %s\n", room->items[i].name, room->items[i].description);
        }
    } else {
        printf("There are no items in this room.\n");
    }
}

void move_room(GameState *game, int room_index) {
    if (room_index >= 0 && room_index < 5) {
        game->current_room = room_index;
        printf("You move to the %s.\n", game->rooms[room_index].name);
    } else {
        printf("You can't go that way!\n");
    }
}

void process_command(GameState *game, const char *command) {
    if (strcmp(command, "look") == 0) {
        describe_current_room(game);
    } else if (strcmp(command, "go kitchen") == 0) {
        move_room(game, 1);
    } else if (strcmp(command, "go library") == 0) {
        move_room(game, 2);
    } else if (strcmp(command, "go bedroom") == 0) {
        move_room(game, 3);
    } else if (strcmp(command, "go hallway") == 0) {
        move_room(game, 4);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    GameState game;
    char command[MAX_DESC_LENGTH];

    initialize_game(&game);
    
    printf("Welcome to the Text Adventure Game!\n");
    printf("You can type 'look' to see what's around you or 'go <room_name>' to enter a new room.\n");
    
    while (1) {
        describe_current_room(&game);
        printf("\n> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline
        
        if (strcmp(command, "quit") == 0) {
            printf("Thanks for playing!\n");
            break;
        } else {
            process_command(&game, command);
        }
    }
    
    return 0;
}