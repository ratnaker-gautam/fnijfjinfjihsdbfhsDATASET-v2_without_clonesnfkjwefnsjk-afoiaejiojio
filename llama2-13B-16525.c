//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 50

// Structure to store information about a room
typedef struct {
    int room_number;
    char *room_name;
    int num_guests;
    int checked_in;
} room_info_t;

// Global variable to store the list of available rooms
room_info_t available_rooms[MAX_ROOMS];

// Function to check if a room is available
int is_room_available(int room_number) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (available_rooms[i].room_number == room_number) {
            return 1;
        }
    }
    return 0;
}

// Function to check in a guest
void check_in(int room_number, char *guest_name) {
    // Check if the room is available
    if (!is_room_available(room_number)) {
        printf("Sorry, there are no available rooms\n");
        return;
    }

    // Update the room's information
    available_rooms[room_number].num_guests++;
    strcpy(available_rooms[room_number].room_name, guest_name);

    // Print a message to the guest
    printf("Welcome to the hotel, %s!\n", guest_name);
}

// Function to check out a guest
void check_out(int room_number) {
    // Check if the room is occupied
    if (available_rooms[room_number].num_guests <= 0) {
        printf("Sorry, there is no one checked in to this room\n");
        return;
    }

    // Update the room's information
    available_rooms[room_number].num_guests--;

    // Print a message to the guest
    printf("Thank you for staying with us!\n");
}

int main() {
    // Print a welcome message
    printf("Welcome to the hotel management system\n");

    // Create some rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        available_rooms[i].room_number = i + 1;
        available_rooms[i].room_name = (char *)malloc(10 * sizeof(char));
        sprintf(available_rooms[i].room_name, "Room %d", i + 1);
    }

    // Print the list of available rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d. %s (%d guests)\n", i + 1, available_rooms[i].room_name, available_rooms[i].num_guests);
    }

    // Check in some guests
    check_in(1, "John");
    check_in(2, "Jane");
    check_in(3, "Bob");

    // Check out some guests
    check_out(1);
    check_out(2);

    // Print the updated list of available rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d. %s (%d guests)\n", i + 1, available_rooms[i].room_name, available_rooms[i].num_guests);
    }

    // Free the memory allocated for the room names
    for (int i = 0; i < MAX_ROOMS; i++) {
        free(available_rooms[i].room_name);
    }

    return 0;
}