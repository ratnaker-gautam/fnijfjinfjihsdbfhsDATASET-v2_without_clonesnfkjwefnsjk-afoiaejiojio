//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a hotel room
typedef struct Room {
    int number;
    char status;
    int occupancy;
} Room;

// Define a structure for a hotel guest
typedef struct Guest {
    char name[20];
    int room_number;
    char status;
} Guest;

// Create an array of rooms
Room rooms[100];

// Create an array of guests
Guest guests[100];

// Function to check if a room is available
int is_room_available(int room_number) {
    for (int i = 0; i < 100; i++) {
        if (rooms[i].number == room_number && rooms[i].status == 'A') {
            return 1;
        }
    }
    return 0;
}

// Function to book a room
int book_room(char *name, int room_number) {
    for (int i = 0; i < 100; i++) {
        if (rooms[i].number == room_number && rooms[i].status == 'A') {
            rooms[i].occupancy = 1;
            strcpy(guests[i].name, name);
            guests[i].room_number = room_number;
            guests[i].status = 'B';
            return 1;
        }
    }
    return 0;
}

// Function to check in a guest
int check_in(char *name) {
    for (int i = 0; i < 100; i++) {
        if (strcmp(guests[i].name, name) == 0 && guests[i].status == 'B') {
            guests[i].status = 'C';
            return 1;
        }
    }
    return 0;
}

// Function to check out a guest
int check_out(char *name) {
    for (int i = 0; i < 100; i++) {
        if (strcmp(guests[i].name, name) == 0 && guests[i].status == 'C') {
            guests[i].status = 'A';
            return 1;
        }
    }
    return 0;
}

int main() {
    // Initialize the rooms and guests
    for (int i = 0; i < 100; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = 'A';
        rooms[i].occupancy = 0;

        guests[i].name[0] = '\0';
        guests[i].room_number = 0;
        guests[i].status = 'A';
    }

    // Check if room is available
    if (is_room_available(10)) {
        // Book a room
        book_room("John Doe", 10);

        // Check in a guest
        check_in("John Doe");

        // Check out a guest
        check_out("John Doe");
    }

    return 0;
}