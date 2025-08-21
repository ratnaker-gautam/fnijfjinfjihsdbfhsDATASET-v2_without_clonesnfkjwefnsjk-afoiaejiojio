//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HOTEL_NAME "Crazy Castle Hotel"
#define NUM_ROOMS 50
#define ROOM_RATES (100 * 10) // in dollars

// Global variables
int num_guests = 0;
int available_rooms = NUM_ROOMS;
struct room {
    int id;
    char name[20];
    int capacity;
    int occupied;
} rooms[NUM_ROOMS];

// Function to check if a room is available
int is_room_available(int id) {
    if (rooms[id].occupied < rooms[id].capacity) {
        return 1;
    } else {
        return 0;
    }
}

// Function to book a room
void book_room(int id) {
    if (is_room_available(id)) {
        rooms[id].occupied++;
        num_guests++;
        printf("Room %d is booked\n", id);
    } else {
        printf("Sorry, no more rooms available\n");
    }
}

// Function to check if the hotel is fully booked
int is_hotel_full() {
    return num_guests >= NUM_ROOMS;
}

// Function to print the available rooms
void print_available_rooms() {
    int i;
    for (i = 0; i < NUM_ROOMS; i++) {
        if (is_room_available(i)) {
            printf("%d. Room %d (%d occupancy)\n", i + 1, i, rooms[i].occupied);
        }
    }
}

int main() {
    srand(time(NULL)); // for random room assignments

    // Initialize rooms
    int i;
    for (i = 0; i < NUM_ROOMS; i++) {
        rooms[i].id = i;
        rooms[i].name[0] = 'R'; // random room name
        rooms[i].capacity = (rand() % 5) + 1;
        rooms[i].occupied = 0;
    }

    // Print available rooms
    print_available_rooms();

    // Loop until the hotel is fully booked
    while (!is_hotel_full()) {
        int choice;
        printf("Choose a room (1-%d): ", NUM_ROOMS);
        scanf("%d", &choice);

        // Book the chosen room
        book_room(choice);
    }

    // Print final room availability
    print_available_rooms();

    return 0;
}