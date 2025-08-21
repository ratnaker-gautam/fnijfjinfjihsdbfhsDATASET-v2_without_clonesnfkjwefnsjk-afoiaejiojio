//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store hotel room information
typedef struct Room {
    int number;
    char status;
    int occupancy;
} Room;

// Define a function to check if a room is available
int isAvailable(Room *room) {
    return room->status == 'A' && room->occupancy == 0;
}

// Define a function to book a room
int bookRoom(Room *room) {
    room->status = 'B';
    room->occupancy = 1;
    return 0;
}

// Define a function to get the room number
int getRoomNumber(Room *room) {
    return room->number;
}

// Define a function to get the room status
char getRoomStatus(Room *room) {
    return room->status;
}

// Define a function to get the room occupancy
int getRoomOccupancy(Room *room) {
    return room->occupancy;
}

int main() {
    // Create an array of rooms
    Room rooms[10];

    // Initialize the rooms
    for (int i = 0; i < 10; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = 'A';
        rooms[i].occupancy = 0;
    }

    // Check if room 5 is available
    if (isAvailable(&rooms[4])) {
        // Book room 5
        bookRoom(&rooms[4]);

        // Get the room number
        int roomNumber = getRoomNumber(&rooms[4]);

        // Get the room status
        char roomStatus = getRoomStatus(&rooms[4]);

        // Get the room occupancy
        int roomOccupancy = getRoomOccupancy(&rooms[4]);

        // Print the results
        printf("Room number: %d\n", roomNumber);
        printf("Room status: %c\n", roomStatus);
        printf("Room occupancy: %d\n", roomOccupancy);
    } else {
        printf("Room 5 is not available.\n");
    }

    return 0;
}