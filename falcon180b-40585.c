//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define MAX_ROOMS 100

// Structure for a room
typedef struct {
    int x, y;
    char name[50];
    int visited;
} Room;

// Function to print a room
void print_room(const Room *room) {
    printf("(%d, %d) %s\n", room->x, room->y, room->name);
}

// Function to generate a random room
Room generate_room() {
    Room room;
    room.x = rand() % ROWS;
    room.y = rand() % COLS;
    sprintf(room.name, "Room %d", rand() % MAX_ROOMS + 1);
    room.visited = 0;
    return room;
}

// Function to check if two rooms are adjacent
int are_adjacent(const Room *room1, const Room *room2) {
    int dx = abs(room1->x - room2->x);
    int dy = abs(room1->y - room2->y);
    return (dx == 1 && dy == 0) || (dx == 0 && dy == 1);
}

// Function to connect two rooms
void connect_rooms(Room *room1, Room *room2) {
    if (are_adjacent(room1, room2)) {
        printf("Connecting %s and %s...\n", room1->name, room2->name);
        room1->visited = 1;
        room2->visited = 1;
    } else {
        printf("Cannot connect %s and %s.\n", room1->name, room2->name);
    }
}

// Function to generate a haunted house
void generate_haunted_house() {
    srand(time(NULL));
    int num_rooms = rand() % MAX_ROOMS + 1;
    Room rooms[MAX_ROOMS];
    for (int i = 0; i < num_rooms; i++) {
        rooms[i] = generate_room();
        printf("Generated room: ");
        print_room(&rooms[i]);
    }
    for (int i = 0; i < num_rooms - 1; i++) {
        int j = i + rand() % (num_rooms - i);
        connect_rooms(&rooms[i], &rooms[j]);
    }
}

int main() {
    generate_haunted_house();
    return 0;
}