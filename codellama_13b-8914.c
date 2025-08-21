//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>

#define MAX_NUM_GHOSTS 10
#define MAX_NUM_ROOMS 10
#define MAX_NUM_DOORS 10
#define MAX_NUM_GHOST_TYPES 3

typedef struct {
    int x, y;
} Coord;

typedef struct {
    Coord coord;
    int ghost_type;
} Ghost;

typedef struct {
    Coord coord;
    int door_type;
} Door;

typedef struct {
    Coord coord;
    bool is_empty;
} Room;

typedef struct {
    Coord coord;
    int num_ghosts;
    Ghost ghosts[MAX_NUM_GHOSTS];
    int num_doors;
    Door doors[MAX_NUM_DOORS];
    int num_rooms;
    Room rooms[MAX_NUM_ROOMS];
} HauntedHouse;

HauntedHouse haunted_house;

void generate_haunted_house(HauntedHouse *house) {
    // Generate coordinates for the rooms
    for (int i = 0; i < house->num_rooms; i++) {
        house->rooms[i].coord.x = rand() % 100;
        house->rooms[i].coord.y = rand() % 100;
    }

    // Generate coordinates for the doors
    for (int i = 0; i < house->num_doors; i++) {
        house->doors[i].coord.x = rand() % 100;
        house->doors[i].coord.y = rand() % 100;
    }

    // Generate coordinates for the ghosts
    for (int i = 0; i < house->num_ghosts; i++) {
        house->ghosts[i].coord.x = rand() % 100;
        house->ghosts[i].coord.y = rand() % 100;
        house->ghosts[i].ghost_type = rand() % MAX_NUM_GHOST_TYPES;
    }
}

void print_haunted_house(HauntedHouse *house) {
    // Print the coordinates of the rooms
    printf("Rooms:\n");
    for (int i = 0; i < house->num_rooms; i++) {
        printf("(%d, %d)\n", house->rooms[i].coord.x, house->rooms[i].coord.y);
    }

    // Print the coordinates of the doors
    printf("Doors:\n");
    for (int i = 0; i < house->num_doors; i++) {
        printf("(%d, %d)\n", house->doors[i].coord.x, house->doors[i].coord.y);
    }

    // Print the coordinates of the ghosts
    printf("Ghosts:\n");
    for (int i = 0; i < house->num_ghosts; i++) {
        printf("(%d, %d) (type %d)\n", house->ghosts[i].coord.x, house->ghosts[i].coord.y, house->ghosts[i].ghost_type);
    }
}

void move_ghosts(HauntedHouse *house) {
    // Move each ghost to a random room
    for (int i = 0; i < house->num_ghosts; i++) {
        int random_room = rand() % house->num_rooms;
        house->ghosts[i].coord.x = house->rooms[random_room].coord.x;
        house->ghosts[i].coord.y = house->rooms[random_room].coord.y;
    }
}

int main() {
    // Initialize the haunted house
    haunted_house.num_rooms = 5;
    haunted_house.num_doors = 3;
    haunted_house.num_ghosts = 10;
    generate_haunted_house(&haunted_house);

    // Print the initial state of the haunted house
    print_haunted_house(&haunted_house);

    // Move the ghosts to random rooms
    move_ghosts(&haunted_house);

    // Print the updated state of the haunted house
    print_haunted_house(&haunted_house);

    return 0;
}