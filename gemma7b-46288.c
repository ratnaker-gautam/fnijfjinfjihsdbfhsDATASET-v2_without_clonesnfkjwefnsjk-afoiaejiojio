//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>

// Define the number of rooms
#define NUM_ROOMS 10

// Define the room structure
typedef struct room {
    int number;
    char status;
    int guests;
} room;

// Create an array of rooms
room rooms[NUM_ROOMS];

// Function to check if a room is available
int is_room_available(int room_number) {
    return rooms[room_number].status == 'A';
}

// Function to book a room
void book_room(int room_number, int guests) {
    rooms[room_number].status = 'B';
    rooms[room_number].guests = guests;
}

// Function to list available rooms
void list_available_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (rooms[i].status == 'A') {
            printf("Room %d is available.\n", rooms[i].number);
        }
    }
}

int main() {
    // Initialize the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = 'A';
        rooms[i].guests = 0;
    }

    // List available rooms
    list_available_rooms();

    // Book a room
    book_room(3, 2);

    // List available rooms after booking
    list_available_rooms();

    return 0;
}