//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define MAX_ROOMS 10
#define MAX_ROOM_SIZE 5
#define MAX_ITEMS 5

// Structure to represent a room
typedef struct {
    int x;
    int y;
    int size;
    int items[MAX_ITEMS];
} Room;

// Function to initialize a random room
void init_room(Room* room) {
    room->x = rand() % ROWS;
    room->y = rand() % COLS;
    room->size = rand() % MAX_ROOM_SIZE + 1;
    for (int i = 0; i < MAX_ITEMS; i++) {
        room->items[i] = rand() % 100;
    }
}

// Function to generate a haunted house
void generate_house(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        init_room(&rooms[i]);
    }
}

// Function to print a room
void print_room(Room room) {
    printf("Room at (%d, %d), size %d:\n", room.x, room.y, room.size);
    printf("Items: ");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%d ", room.items[i]);
    }
    printf("\n");
}

// Function to print the haunted house
void print_house(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        print_room(rooms[i]);
    }
}

int main() {
    srand(time(NULL));

    Room rooms[MAX_ROOMS];
    generate_house(rooms);
    print_house(rooms);

    return 0;
}