//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Create a struct to represent a room.
typedef struct Room {
    char* name;
    char* description;
    int num_exits;
    char** exits;
} Room;

// Create a struct to represent a player.
typedef struct Player {
    char* name;
    Room* current_room;
    int health;
} Player;

// Create a function to create a new room.
Room* create_room(char* name, char* description, int num_exits, char** exits) {
    Room* room = malloc(sizeof(Room));
    room->name = name;
    room->description = description;
    room->num_exits = num_exits;
    room->exits = exits;
    return room;
}

// Create a function to create a new player.
Player* create_player(char* name, Room* current_room, int health) {
    Player* player = malloc(sizeof(Player));
    player->name = name;
    player->current_room = current_room;
    player->health = health;
    return player;
}

// Create a function to print the description of a room.
void print_room(Room* room) {
    printf("You are in %s.\n", room->name);
    printf("%s\n", room->description);
    printf("Exits: ");
    for (int i = 0; i < room->num_exits; i++) {
        printf("%s ", room->exits[i]);
    }
    printf("\n");
}

// Create a function to move the player to a new room.
void move_player(Player* player, char* exit) {
    for (int i = 0; i < player->current_room->num_exits; i++) {
        if (strcmp(exit, player->current_room->exits[i]) == 0) {
            player->current_room = create_room(exit, "You are in a new room.", 0, NULL);
            break;
        }
    }
}

// Create a function to handle player input.
void handle_input(Player* player) {
    char input[256];
    printf("> ");
    fgets(input, 256, stdin);

    char* command = strtok(input, " ");
    char* argument = strtok(NULL, " ");

    if (strcmp(command, "go") == 0) {
        move_player(player, argument);
    } else if (strcmp(command, "look") == 0) {
        print_room(player->current_room);
    } else if (strcmp(command, "quit") == 0) {
        exit(0);
    } else {
        printf("I don't understand that command.\n");
    }
}

// Create a function to start the game.
void start_game() {
    // Create the rooms.
    Room* room1 = create_room("Room 1", "This is the first room.", 2, (char*[]){"north", "south"});
    Room* room2 = create_room("Room 2", "This is the second room.", 2, (char*[]){"east", "west"});
    Room* room3 = create_room("Room 3", "This is the third room.", 1, (char*[]){"south"});

    // Create the player.
    Player* player = create_player("Player 1", room1, 100);

    // Start the game loop.
    while (1) {
        print_room(player->current_room);
        handle_input(player);
    }
}

int main() {
    start_game();
    return 0;
}