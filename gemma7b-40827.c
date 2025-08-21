//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

// Define the number of rooms in the hotel
#define NUM_ROOMS 100

// Define the room status
#define AVAILABLE 0
#define OCCUPIED 1
#define DIRTY 2

// Define the room type
#define STANDARD 0
#define SUPERIOR 1
#define SUITE 2

// Create a structure to represent a room
typedef struct Room {
    int room_number;
    int status;
    int type;
    char guest_name[50];
} Room;

// Create a function to check if a room is available
int is_room_available(Room *room) {
    return room->status == AVAILABLE;
}

// Create a function to occupy a room
void occupy_room(Room *room, char *guest_name) {
    room->status = OCCUPIED;
    strcpy(room->guest_name, guest_name);
}

// Create a function to clean a room
void clean_room(Room *room) {
    room->status = AVAILABLE;
    memset(room->guest_name, 0, 50);
}

// Create a function to get the room type
char *get_room_type(int type) {
    switch (type) {
        case STANDARD:
            return "Standard";
        case SUPERIOR:
            return "Superior";
        case SUITE:
            return "Suite";
        default:
            return "Invalid";
    }
}

// Main function
int main() {
    // Create an array of rooms
    Room rooms[NUM_ROOMS];

    // Initialize the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].status = AVAILABLE;
        rooms[i].type = STANDARD;
        rooms[i].guest_name[0] = '\0';
    }

    // Occupy a room
    occupy_room(&rooms[0], "John Doe");

    // Clean a room
    clean_room(&rooms[1]);

    // Get the room type
    printf("Room type: %s\n", get_room_type(rooms[0].type));

    // Print the room status
    printf("Room status: %d\n", rooms[0].status);

    // Print the guest name
    printf("Guest name: %s\n", rooms[0].guest_name);

    return 0;
}