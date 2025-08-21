//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

// Define the number of rooms in the hotel
#define NUM_ROOMS 100

// Define the room status (available, occupied, dirty)
#define AVAILABLE 0
#define OCCUPIED 1
#define DIRTY 2

// Define the room type (single, double, suite)
#define SINGLE 1
#define DOUBLE 2
#define SUITE 3

// Create a structure to store room information
typedef struct Room {
    int room_number;
    int status;
    int type;
    char guest_name[50];
} Room;

// Create an array of rooms
Room rooms[NUM_ROOMS];

// Function to check if a room is available
int is_room_available(int room_number) {
    return rooms[room_number].status == AVAILABLE;
}

// Function to occupy a room
void occupy_room(int room_number, char* guest_name) {
    rooms[room_number].status = OCCUPIED;
    strcpy(rooms[room_number].guest_name, guest_name);
}

// Function to make a room dirty
void make_room_dirty(int room_number) {
    rooms[room_number].status = DIRTY;
}

// Function to list all available rooms
void list_available_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (rooms[i].status == AVAILABLE) {
            printf("Room number: %d, Type: %d, Guest name: %s\n", rooms[i].room_number, rooms[i].type, rooms[i].guest_name);
        }
    }
}

int main() {
    // Initialize the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].status = AVAILABLE;
        rooms[i].type = SINGLE;
        rooms[i].guest_name[0] = '\0';
    }

    // Occupy a room
    occupy_room(10, "John Doe");

    // Make a room dirty
    make_room_dirty(20);

    // List all available rooms
    list_available_rooms();

    return 0;
}