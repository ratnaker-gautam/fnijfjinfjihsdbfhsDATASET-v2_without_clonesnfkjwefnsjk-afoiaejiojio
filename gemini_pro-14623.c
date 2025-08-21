//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 10

typedef struct room {
    int north;
    int south;
    int east;
    int west;
    char *description;
} room;

room rooms[NUM_ROOMS];

void generate_rooms() {
    int i;

    for (i = 0; i < NUM_ROOMS; i++) {
        rooms[i].north = -1;
        rooms[i].south = -1;
        rooms[i].east = -1;
        rooms[i].west = -1;
        rooms[i].description = NULL;
    }

    // Create a random number generator
    srand(time(NULL));

    // Generate a random description for each room
    for (i = 0; i < NUM_ROOMS; i++) {
        rooms[i].description = malloc(50);
        sprintf(rooms[i].description, "This is room %d. It is a dark and scary place.", i);
    }

    // Generate random connections between the rooms
    for (i = 0; i < NUM_ROOMS; i++) {
        if (rand() % 2 == 0) {
            rooms[i].north = rand() % NUM_ROOMS;
        }
        if (rand() % 2 == 0) {
            rooms[i].south = rand() % NUM_ROOMS;
        }
        if (rand() % 2 == 0) {
            rooms[i].east = rand() % NUM_ROOMS;
        }
        if (rand() % 2 == 0) {
            rooms[i].west = rand() % NUM_ROOMS;
        }
    }
}

void print_room(int room_number) {
    printf("%s\n", rooms[room_number].description);
    printf("You can go: ");
    if (rooms[room_number].north != -1) {
        printf("north, ");
    }
    if (rooms[room_number].south != -1) {
        printf("south, ");
    }
    if (rooms[room_number].east != -1) {
        printf("east, ");
    }
    if (rooms[room_number].west != -1) {
        printf("west");
    }
    printf("\n");
}

int main() {
    int current_room;
    char input[10];

    // Generate the rooms
    generate_rooms();

    // Start the player in a random room
    current_room = rand() % NUM_ROOMS;

    // Print the room description
    print_room(current_room);

    // Get input from the player
    while (1) {
        printf("> ");
        scanf("%s", input);

        if (strcmp(input, "n") == 0) {
            if (rooms[current_room].north != -1) {
                current_room = rooms[current_room].north;
                print_room(current_room);
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(input, "s") == 0) {
            if (rooms[current_room].south != -1) {
                current_room = rooms[current_room].south;
                print_room(current_room);
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(input, "e") == 0) {
            if (rooms[current_room].east != -1) {
                current_room = rooms[current_room].east;
                print_room(current_room);
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(input, "w") == 0) {
            if (rooms[current_room].west != -1) {
                current_room = rooms[current_room].west;
                print_room(current_room);
            } else {
                printf("You can't go that way.\n");
            }
        } else if (strcmp(input, "q") == 0) {
            break;
        } else {
            printf("I don't understand that command.\n");
        }
    }

    return 0;
}