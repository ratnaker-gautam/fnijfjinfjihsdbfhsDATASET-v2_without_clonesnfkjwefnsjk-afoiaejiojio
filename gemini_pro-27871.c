//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible rooms in the haunted house
enum room_type {
    HALLWAY,
    PARLOR,
    KITCHEN,
    LIBRARY,
    DINING_ROOM,
    BEDROOM,
    ATTIC
};

// Define the possible events that can happen in each room
enum event_type {
    NONE,
    CREAK,
    GROAN,
    BANG,
    SCREAM,
    GHOST
};

// Structure to represent a room in the haunted house
struct room {
    enum room_type type;
    enum event_type event;
};

// Function to generate a random room
struct room generate_room() {
    struct room room;
    room.type = rand() % 7;
    room.event = rand() % 6;
    return room;
}

// Function to print the room
void print_room(struct room room) {
    switch (room.type) {
        case HALLWAY:
            printf("You are in the hallway.\n");
            break;
        case PARLOR:
            printf("You are in the parlor.\n");
            break;
        case KITCHEN:
            printf("You are in the kitchen.\n");
            break;
        case LIBRARY:
            printf("You are in the library.\n");
            break;
        case DINING_ROOM:
            printf("You are in the dining room.\n");
            break;
        case BEDROOM:
            printf("You are in the bedroom.\n");
            break;
        case ATTIC:
            printf("You are in the attic.\n");
            break;
    }
    switch (room.event) {
        case NONE:
            printf("Nothing happens.\n");
            break;
        case CREAK:
            printf("You hear a creak.\n");
            break;
        case GROAN:
            printf("You hear a groan.\n");
            break;
        case BANG:
            printf("You hear a bang.\n");
            break;
        case SCREAM:
            printf("You hear a scream.\n");
            break;
        case GHOST:
            printf("You see a ghost!\n");
            break;
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random haunted house
    struct room rooms[7];
    for (int i = 0; i < 7; i++) {
        rooms[i] = generate_room();
    }

    // Print the haunted house
    for (int i = 0; i < 7; i++) {
        print_room(rooms[i]);
    }

    return 0;
}