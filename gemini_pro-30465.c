//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_EXITS 6

typedef struct room {
    char description[256];
    int exits[MAX_EXITS];
} room_t;

room_t rooms[MAX_ROOMS];
int current_room = 0;

void print_room_description() {
    printf("%s\n", rooms[current_room].description);
}

void print_room_exits() {
    for (int i = 0; i < MAX_EXITS; i++) {
        if (rooms[current_room].exits[i] != -1) {
            printf("%d: %s\n", i + 1, rooms[rooms[current_room].exits[i]].description);
        }
    }
}

int main() {
    // Initialize the rooms
    strcpy(rooms[0].description, "You are in a small, dark room. There is a door to the north.");
    rooms[0].exits[0] = 1;
    rooms[0].exits[1] = -1;
    rooms[0].exits[2] = -1;
    rooms[0].exits[3] = -1;
    rooms[0].exits[4] = -1;
    rooms[0].exits[5] = -1;

    strcpy(rooms[1].description, "You are in a larger room, with a window to the east and a door to the south.");
    rooms[1].exits[0] = -1;
    rooms[1].exits[1] = 2;
    rooms[1].exits[2] = 0;
    rooms[1].exits[3] = -1;
    rooms[1].exits[4] = -1;
    rooms[1].exits[5] = -1;

    strcpy(rooms[2].description, "You are in a bright room, with a door to the west.");
    rooms[2].exits[0] = -1;
    rooms[2].exits[1] = -1;
    rooms[2].exits[2] = 1;
    rooms[2].exits[3] = -1;
    rooms[2].exits[4] = -1;
    rooms[2].exits[5] = -1;

    // Game loop
    while (1) {
        // Print the room description and exits
        print_room_description();
        print_room_exits();

        // Get the player's input
        char input[256];
        printf("> ");
        fgets(input, 256, stdin);

        // Parse the player's input
        int exit = atoi(input) - 1;

        // Check if the player's input is valid
        if (exit < 0 || exit >= MAX_EXITS || rooms[current_room].exits[exit] == -1) {
            printf("Invalid input\n");
            continue;
        }

        // Move to the next room
        current_room = rooms[current_room].exits[exit];
    }

    return 0;
}