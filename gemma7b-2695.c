//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a room
typedef struct room {
    int room_number;
    char status;
    int occupancy;
} room;

// Define a structure for a guest
typedef struct guest {
    char name[20];
    int room_number;
    int days_stayed;
} guest;

// Create an array of rooms
room rooms[10];

// Create an array of guests
guest guests[20];

// Function to check if a room is available
int is_room_available(int room_number) {
    for (int i = 0; i < 10; i++) {
        if (rooms[i].room_number == room_number && rooms[i].status == 'A') {
            return 1;
        }
    }
    return 0;
}

// Function to check if a guest is registered
int is_guest_registered(char name) {
    for (int i = 0; i < 20; i++) {
        if (guests[i].name[0] == name) {
            return 1;
        }
    }
    return 0;
}

// Function to register a guest
void register_guest(char name, int room_number, int days_stayed) {
    for (int i = 0; i < 20; i++) {
        if (guests[i].name[0] == '\0') {
            guests[i].name[0] = name;
            guests[i].room_number = room_number;
            guests[i].days_stayed = days_stayed;
            return;
        }
    }
    printf("Error: No room available");
}

// Function to check out a guest
void check_out(char name) {
    for (int i = 0; i < 20; i++) {
        if (guests[i].name[0] == name) {
            guests[i].name[0] = '\0';
            guests[i].room_number = -1;
            guests[i].days_stayed = 0;
            return;
        }
    }
    printf("Error: Guest not found");
}

int main() {
    // Initialize the rooms and guests
    for (int i = 0; i < 10; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].status = 'A';
        rooms[i].occupancy = 0;
    }
    for (int i = 0; i < 20; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_number = -1;
        guests[i].days_stayed = 0;
    }

    // Check if a room is available
    if (is_room_available(5)) {
        printf("Room 5 is available");
    }

    // Register a guest
    register_guest("John Doe", 3, 5);

    // Check out a guest
    check_out("John Doe");

    return 0;
}