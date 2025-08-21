//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_ROOMS 10

// Structure to store room information.
typedef struct {
    char name[20];
    char description[80];
    int num_exits;
    int exits[MAX_ROOMS];
} room;

// Array of rooms.
room rooms[MAX_ROOMS];

// Current room the player is in.
int current_room;

// Function to initialize the game.
void initialize_game() {
    // Set up the rooms.
    strcpy(rooms[0].name, "The Entrance");
    strcpy(rooms[0].description, "You are standing in a small, dimly lit room. There is a door to the north.");
    rooms[0].num_exits = 1;
    rooms[0].exits[0] = 1;

    strcpy(rooms[1].name, "The Main Hall");
    strcpy(rooms[1].description, "You are standing in a large, open hall. There are doors to the north, east, south, and west.");
    rooms[1].num_exits = 4;
    rooms[1].exits[0] = 0;
    rooms[1].exits[1] = 2;
    rooms[1].exits[2] = 3;
    rooms[1].exits[3] = 4;

    strcpy(rooms[2].name, "The Library");
    strcpy(rooms[2].description, "You are standing in a large, dimly lit library. There are bookshelves lining the walls, and a desk in the center of the room.");
    rooms[2].num_exits = 1;
    rooms[2].exits[0] = 1;

    strcpy(rooms[3].name, "The Dining Room");
    strcpy(rooms[3].description, "You are standing in a large, elegant dining room. There is a long table in the center of the room, and chairs arranged around it.");
    rooms[3].num_exits = 1;
    rooms[3].exits[0] = 1;

    strcpy(rooms[4].name, "The Kitchen");
    strcpy(rooms[4].description, "You are standing in a small, cluttered kitchen. There is a stove, oven, and refrigerator in the room.");
    rooms[4].num_exits = 1;
    rooms[4].exits[0] = 1;

    // Set the current room to the entrance.
    current_room = 0;
}

// Function to print the current room's information.
void print_room() {
    printf("%s\n", rooms[current_room].name);
    printf("%s\n", rooms[current_room].description);
    printf("Exits:");
    for (int i = 0; i < rooms[current_room].num_exits; i++) {
        printf(" %s", rooms[rooms[current_room].exits[i]].name);
    }
    printf("\n");
}

// Function to get the player's input.
int get_input() {
    char input[20];
    printf("> ");
    scanf("%s", input);
    if (strcmp(input, "north") == 0) {
        return 0;
    } else if (strcmp(input, "east") == 0) {
        return 1;
    } else if (strcmp(input, "south") == 0) {
        return 2;
    } else if (strcmp(input, "west") == 0) {
        return 3;
    } else {
        return -1;
    }
}

// Function to move the player to a new room.
int move_player(int direction) {
    if (direction >= 0 && direction < rooms[current_room].num_exits) {
        current_room = rooms[current_room].exits[direction];
        return 0;
    } else {
        return -1;
    }
}

// Main game loop.
int main() {
    // Initialize the game.
    initialize_game();

    // Print the starting room.
    print_room();

    // Main game loop.
    while (1) {
        // Get the player's input.
        int direction = get_input();

        // Move the player to a new room.
        if (move_player(direction) == 0) {
            // Print the new room.
            print_room();
        } else {
            printf("Invalid direction.\n");
        }
    }

    return 0;
}