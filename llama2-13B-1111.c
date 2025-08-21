//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 50

// Define a structure to hold information about a hotel room
typedef struct {
    char name[20];    // Room name
    int num_guests;   // Number of guests in the room
    int avail;       // Room availability (0 = unavailable, 1 = available)
} room_t;

// Define an array to store information about all the hotel rooms
room_t rooms[MAX_ROOMS];

// Define a function to print out the room information
void print_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].avail == 1) {
            printf("%d: %s (%d guests)\n", i, rooms[i].name, rooms[i].num_guests);
        }
    }
}

// Define a function to check if a room is available
int is_room_available(int room_number) {
    return rooms[room_number].avail == 1;
}

// Define a function to book a room
void book_room(int room_number) {
    if (is_room_available(room_number)) {
        rooms[room_number].num_guests++;
        rooms[room_number].avail = 0;
        printf("Room %d is now booked (%d guests)\n", room_number, rooms[room_number].num_guests);
    } else {
        printf("Room %d is not available\n", room_number);
    }
}

// Define a function to release a room
void release_room(int room_number) {
    if (rooms[room_number].num_guests > 0) {
        rooms[room_number].num_guests--;
        rooms[room_number].avail = 1;
        printf("Room %d is now available (%d guests)\n", room_number, rooms[room_number].num_guests);
    } else {
        printf("Room %d is already empty\n", room_number);
    }
}

// Define a function to check if a guest has checked out
int has_guest_checked_out(int room_number) {
    return rooms[room_number].num_guests == 0;
}

// Define a function to check if a guest has checked in
int has_guest_checked_in(int room_number) {
    return rooms[room_number].num_guests > 0;
}

// Define a function to print out the current status of a room
void print_room_status(int room_number) {
    if (has_guest_checked_in(room_number)) {
        printf("Room %d is currently occupied by %d guests\n", room_number, rooms[room_number].num_guests);
    } else {
        printf("Room %d is currently empty\n", room_number);
    }
}

int main() {
    // Initialize the room information
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].avail = 1;
        rooms[i].num_guests = 0;
        strcpy(rooms[i].name, "Room ");
        rooms[i].name[strcspn(rooms[i].name, "Room ")] = '\0';
    }

    // Print out the initial room information
    print_rooms();

    // Book some rooms
    book_room(1);
    book_room(3);
    book_room(5);

    // Release some rooms
    release_room(2);
    release_room(4);

    // Check the status of some rooms
    print_room_status(1);
    print_room_status(3);
    print_room_status(5);

    // Check if a guest has checked out
    if (has_guest_checked_out(1)) {
        printf("Guest has checked out of Room 1\n");
    }

    return 0;
}