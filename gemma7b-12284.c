//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a room
typedef struct Room {
    int room_number;
    char room_type;
    int available;
    int occupied;
} Room;

// Define a function to check if a room is available
int is_room_available(Room *room) {
    return room->available;
}

// Define a function to occupy a room
void occupy_room(Room *room) {
    room->occupied = 1;
}

// Define a function to free a room
void free_room(Room *room) {
    room->occupied = 0;
}

// Create an array of rooms
Room rooms[10] = {
    {1, 'A', 1, 0},
    {2, 'B', 1, 0},
    {3, 'A', 1, 0},
    {4, 'B', 1, 0},
    {5, 'A', 1, 0},
    {6, 'B', 1, 0},
    {7, 'A', 1, 0},
    {8, 'B', 1, 0},
    {9, 'A', 1, 0},
    {10, 'B', 1, 0}
};

// Main function
int main() {
    // Check if room 3 is available
    if (is_room_available(&rooms[2])) {
        // Occupy room 3
        occupy_room(&rooms[2]);
        // Print room 3 is occupied
        printf("Room 3 is occupied.\n");
    } else {
        // Print room 3 is not available
        printf("Room 3 is not available.\n");
    }

    // Free room 5
    free_room(&rooms[4]);
    // Print room 5 is available
    printf("Room 5 is available.\n");

    return 0;
}