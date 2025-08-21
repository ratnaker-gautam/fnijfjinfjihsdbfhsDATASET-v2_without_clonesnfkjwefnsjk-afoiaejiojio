//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a hotel room
typedef struct Room {
    int room_no;
    char status;
    int occupancy;
} Room;

// Define a function to check if a room is available
int is_room_available(Room *room) {
    return room->status == 'A' && room->occupancy == 0;
}

// Define a function to book a room
void book_room(Room *room) {
    room->status = 'B';
    room->occupancy = 1;
}

// Define a function to check out of a room
void check_out(Room *room) {
    room->status = 'A';
    room->occupancy = 0;
}

int main() {
    // Create an array of rooms
    Room rooms[10];

    // Initialize the rooms
    for (int i = 0; i < 10; i++) {
        rooms[i].room_no = i + 1;
        rooms[i].status = 'A';
        rooms[i].occupancy = 0;
    }

    // Check if room 5 is available
    if (is_room_available(&rooms[4])) {
        // Book room 5
        book_room(&rooms[4]);

        // Check if room 5 is booked
        if (is_room_available(&rooms[4])) {
            printf("Error: room is not available");
        } else {
            printf("Room 5 is booked");
        }
    } else {
        printf("Room 5 is not available");
    }

    // Check out of room 5
    check_out(&rooms[4]);

    // Check if room 5 is available again
    if (is_room_available(&rooms[4])) {
        printf("Room 5 is available");
    } else {
        printf("Room 5 is not available");
    }

    return 0;
}