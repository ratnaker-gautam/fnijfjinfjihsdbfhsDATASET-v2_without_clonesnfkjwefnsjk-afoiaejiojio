//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_DOORS 4

typedef struct room {
    int num_doors;
    int doors[MAX_DOORS];
    int visited;
} room;

typedef struct haunted_house {
    room rooms[MAX_ROOMS];
    int num_rooms;
} haunted_house;

void print_room(room *room) {
    printf("Room %d has %d doors: ", room->num_doors, room->num_doors);
    for (int i = 0; i < room->num_doors; i++) {
        printf("%d ", room->doors[i]);
    }
    printf("\n");
}

void print_haunted_house(haunted_house *house) {
    for (int i = 0; i < house->num_rooms; i++) {
        print_room(&house->rooms[i]);
    }
}

void generate_haunted_house(haunted_house *house) {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the number of rooms
    house->num_rooms = rand() % MAX_ROOMS + 1;

    // Generate the rooms
    for (int i = 0; i < house->num_rooms; i++) {
        // Generate the number of doors
        house->rooms[i].num_doors = rand() % MAX_DOORS + 1;

        // Generate the doors
        for (int j = 0; j < house->rooms[i].num_doors; j++) {
            house->rooms[i].doors[j] = rand() % house->num_rooms;
        }

        // Mark the room as unvisited
        house->rooms[i].visited = 0;
    }
}

int simulate_haunted_house(haunted_house *house) {
    // Initialize the simulation
    int current_room = 0;
    int steps = 0;

    // While the current room has not been visited
    while (!house->rooms[current_room].visited) {
        // Mark the current room as visited
        house->rooms[current_room].visited = 1;

        // Increment the number of steps
        steps++;

        // Choose a random door
        int door = rand() % house->rooms[current_room].num_doors;

        // Move to the next room
        current_room = house->rooms[current_room].doors[door];
    }

    // Return the number of steps taken
    return steps;
}

int main() {
    // Generate a haunted house
    haunted_house house;
    generate_haunted_house(&house);

    // Print the haunted house
    print_haunted_house(&house);

    // Simulate the haunted house
    int steps = simulate_haunted_house(&house);

    // Print the number of steps taken
    printf("Number of steps taken: %d\n", steps);

    return 0;
}