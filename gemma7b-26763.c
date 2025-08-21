//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>

// Define the number of rooms
#define NUM_ROOMS 100

// Define the room status
#define AVAILABLE 0
#define OCCUPIED 1
#define DIRTY 2

// Define the room type
#define STANDARD 0
#define DELUXE 1
#define FAMILY 2

// Define the customer type
#define ADULT 0
#define CHILD 1
#define SENIOR 2

// Create an array of rooms
struct room {
    int number;
    int status;
    int type;
    int customer;
};

struct room rooms[NUM_ROOMS];

// Function to check if a room is available
int is_room_available(int room_number) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (rooms[i].number == room_number && rooms[i].status == AVAILABLE) {
            return 1;
        }
    }
    return 0;
}

// Function to book a room
void book_room(int room_number, int customer_type) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (rooms[i].number == room_number && rooms[i].status == AVAILABLE) {
            rooms[i].status = OCCUPIED;
            rooms[i].customer = customer_type;
            printf("Room %d booked for customer type %d.\n", rooms[i].number, rooms[i].customer);
            return;
        }
    }
    printf("Error: Room not available.\n");
}

// Function to clean a room
void clean_room(int room_number) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (rooms[i].number == room_number && rooms[i].status == DIRTY) {
            rooms[i].status = AVAILABLE;
            printf("Room %d cleaned.\n", rooms[i].number);
            return;
        }
    }
    printf("Error: Room not found.\n");
}

int main() {
    // Initialize the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = AVAILABLE;
        rooms[i].type = STANDARD;
        rooms[i].customer = -1;
    }

    // Book a room
    book_room(10, ADULT);

    // Clean a room
    clean_room(10);

    // Check if a room is available
    if (is_room_available(10)) {
        printf("Room 10 is available.\n");
    } else {
        printf("Room 10 is not available.\n");
    }

    return 0;
}