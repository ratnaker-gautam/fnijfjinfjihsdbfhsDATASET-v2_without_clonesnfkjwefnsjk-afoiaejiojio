//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_DOORS 4

typedef struct room {
    int north;
    int south;
    int east;
    int west;
    int visited;
} room;

room rooms[MAX_ROOMS];
int num_rooms = 0;

void generate_rooms() {
    // Create a random number generator
    srand(time(NULL));

    // Create the first room
    rooms[0].north = -1;
    rooms[0].south = -1;
    rooms[0].east = -1;
    rooms[0].west = -1;
    rooms[0].visited = 0;
    num_rooms++;

    // Create the remaining rooms
    for (int i = 1; i < MAX_ROOMS; i++) {
        // Choose a random number of doors for this room
        int num_doors = rand() % MAX_DOORS;

        // Create the doors for this room
        for (int j = 0; j < num_doors; j++) {
            // Choose a random direction for this door
            int direction = rand() % 4;

            // If the door is in a valid direction, add it to the room
            if (direction == 0 && rooms[i - 1].south == -1) {
                rooms[i].north = i - 1;
                rooms[i - 1].south = i;
            } else if (direction == 1 && rooms[i - 1].north == -1) {
                rooms[i].south = i - 1;
                rooms[i - 1].north = i;
            } else if (direction == 2 && rooms[i - 1].east == -1) {
                rooms[i].west = i - 1;
                rooms[i - 1].east = i;
            } else if (direction == 3 && rooms[i - 1].west == -1) {
                rooms[i].east = i - 1;
                rooms[i - 1].west = i;
            }
        }

        // Mark the room as visited
        rooms[i].visited = 0;

        // Increment the number of rooms
        num_rooms++;
    }
}

void print_rooms() {
    for (int i = 0; i < num_rooms; i++) {
        printf("Room %d:\n", i);
        printf("  North: %d\n", rooms[i].north);
        printf("  South: %d\n", rooms[i].south);
        printf("  East: %d\n", rooms[i].east);
        printf("  West: %d\n", rooms[i].west);
        printf("  Visited: %d\n", rooms[i].visited);
        printf("\n");
    }
}

int main() {
    // Generate the rooms
    generate_rooms();

    // Print the rooms
    print_rooms();

    return 0;
}