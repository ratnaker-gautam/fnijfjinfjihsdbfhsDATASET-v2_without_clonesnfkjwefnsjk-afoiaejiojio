//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of rooms in the hotel
#define NUM_ROOMS 100

// Define the room structure
typedef struct Room {
    int room_number;
    char status;
    char occupancy;
    char type;
    int price;
} Room;

// Create an array of rooms
Room rooms[NUM_ROOMS];

// Function to find a room
Room *find_room(int room_number) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (rooms[i].room_number == room_number) {
            return &rooms[i];
        }
    }

    return NULL;
}

// Function to check if a room is available
int is_room_available(int room_number) {
    Room *room = find_room(room_number);

    if (room) {
        return room->status == 'A';
    }

    return 0;
}

// Function to book a room
void book_room(int room_number, char occupancy, char type, int price) {
    Room *room = find_room(room_number);

    if (room) {
        room->status = 'B';
        room->occupancy = occupancy;
        room->type = type;
        room->price = price;
    }
}

// Function to get the room price
int get_room_price(int room_number) {
    Room *room = find_room(room_number);

    if (room) {
        return room->price;
    }

    return -1;
}

int main() {
    // Initialize the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].status = 'A';
        rooms[i].occupancy = 'N';
        rooms[i].type = 'S';
        rooms[i].price = 100;
    }

    // Book a room
    book_room(10, 'O', 'D', 200);

    // Get the room price
    int price = get_room_price(10);

    // Print the room price
    printf("The room price is: %d", price);

    return 0;
}