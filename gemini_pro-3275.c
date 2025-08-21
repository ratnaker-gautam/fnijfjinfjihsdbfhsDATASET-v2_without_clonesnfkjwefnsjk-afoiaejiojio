//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_DOORS 4

struct room {
    int num_doors;
    int doors[MAX_DOORS];
    int visited;
};

struct house {
    struct room rooms[MAX_ROOMS];
    int num_rooms;
};

void create_house(struct house *house) {
    int i, j;

    // Initialize the house
    house->num_rooms = 0;

    // Create the rooms
    for (i = 0; i < MAX_ROOMS; i++) {
        house->rooms[i].num_doors = 0;
        house->rooms[i].visited = 0;
    }

    // Create the doors
    for (i = 0; i < MAX_ROOMS; i++) {
        for (j = 0; j < MAX_DOORS; j++) {
            house->rooms[i].doors[j] = -1;
        }
    }

    // Connect the rooms
    for (i = 0; i < MAX_ROOMS; i++) {
        for (j = 0; j < MAX_DOORS; j++) {
            if (house->rooms[i].doors[j] == -1) {
                int door = rand() % MAX_ROOMS;
                while (door == i || house->rooms[door].doors[j] != -1) {
                    door = rand() % MAX_ROOMS;
                }
                house->rooms[i].doors[j] = door;
                house->rooms[door].doors[j] = i;
            }
        }
    }
}

void print_house(struct house *house) {
    int i, j;

    // Print the rooms
    for (i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d:\n", i);
        for (j = 0; j < MAX_DOORS; j++) {
            if (house->rooms[i].doors[j] != -1) {
                printf("  Door %d: Room %d\n", j, house->rooms[i].doors[j]);
            }
        }
    }
}

int main() {
    struct house house;

    // Create the house
    create_house(&house);

    // Print the house
    print_house(&house);

    return 0;
}