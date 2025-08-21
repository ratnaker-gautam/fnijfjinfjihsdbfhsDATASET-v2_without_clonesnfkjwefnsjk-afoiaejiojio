//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// enum for room types
typedef enum {
    ROOM_EMPTY,
    ROOM_HALLWAY,
    ROOM_DOOR,
    ROOM_WINDOW,
    ROOM_STAIRS,
    ROOM_CLOSET,
    ROOM_ATTIC,
    ROOM_BASEMENT
} room_type;

// struct for a room
typedef struct {
    room_type type;
    int exits[4]; // 0 = north, 1 = east, 2 = south, 3 = west
    int objects[5]; // 0 = door, 1 = window, 2 = stairs, 3 = closet, 4 = attic
} room;

// function to generate a random room
room generate_room() {
    room r;

    // set the room type
    r.type = rand() % ROOM_BASEMENT + 1;

    // set the exits
    for (int i = 0; i < 4; i++) {
        r.exits[i] = (rand() % 2 == 1) ? 1 : 0;
    }

    // set the objects
    for (int i = 0; i < 5; i++) {
        r.objects[i] = (rand() % 2 == 1) ? 1 : 0;
    }

    return r;
}

// function to print a room
void print_room(room r) {
    printf("Room type: %d\n", r.type);
    printf("Exits:\n");
    for (int i = 0; i < 4; i++) {
        printf(" %d", r.exits[i]);
    }
    printf("\n");
    printf("Objects:\n");
    for (int i = 0; i < 5; i++) {
        printf(" %d", r.objects[i]);
    }
    printf("\n");
}

// main function
int main() {
    // seed the random number generator
    srand(time(NULL));

    // generate a random haunted house
    room house[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            house[i][j] = generate_room();
        }
    }

    // print the haunted house
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            print_room(house[i][j]);
        }
    }

    return 0;
}