//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of rooms in the hotel
#define MAX_ROOMS 100

// Define the structure of a room
typedef struct Room {
    int room_number;
    bool is_occupied;
    char *guest_name;
} Room;

// Define the structure of the hotel
typedef struct Hotel {
    Room rooms[MAX_ROOMS];
    int num_rooms;
} Hotel;

// Function to initialize the hotel
void init_hotel(Hotel *hotel) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].room_number = i + 1;
        hotel->rooms[i].is_occupied = false;
        hotel->rooms[i].guest_name = NULL;
    }
    hotel->num_rooms = MAX_ROOMS;
}

// Function to check in a guest
void check_in_guest(Hotel *hotel, char *guest_name) {
    // Find an unoccupied room
    int room_number = -1;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel->rooms[i].is_occupied) {
            room_number = hotel->rooms[i].room_number;
            break;
        }
    }

    // If there are no unoccupied rooms, return an error
    if (room_number == -1) {
        printf("Sorry, there are no unoccupied rooms available.\n");
        return;
    }

    // Check in the guest
    hotel->rooms[room_number - 1].is_occupied = true;
    hotel->rooms[room_number - 1].guest_name = strdup(guest_name);

    // Print a confirmation message
    printf("Guest %s has been checked in to room %d.\n", guest_name, room_number);
}

// Function to check out a guest
void check_out_guest(Hotel *hotel, int room_number) {
    // Find the room with the given room number
    Room *room = NULL;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel->rooms[i].room_number == room_number) {
            room = &hotel->rooms[i];
            break;
        }
    }

    // If the room is not found, return an error
    if (room == NULL) {
        printf("Sorry, there is no room with that room number.\n");
        return;
    }

    // Check out the guest
    room->is_occupied = false;
    free(room->guest_name);
    room->guest_name = NULL;

    // Print a confirmation message
    printf("Guest has been checked out of room %d.\n", room_number);
}

// Function to print the hotel status
void print_hotel_status(Hotel *hotel) {
    printf("Hotel Status:\n");
    printf("---------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: ", hotel->rooms[i].room_number);
        if (hotel->rooms[i].is_occupied) {
            printf("Occupied by %s\n", hotel->rooms[i].guest_name);
        } else {
            printf("Unoccupied\n");
        }
    }
}

// Main function
int main() {
    // Initialize the hotel
    Hotel hotel;
    init_hotel(&hotel);

    // Check in some guests
    check_in_guest(&hotel, "John Smith");
    check_in_guest(&hotel, "Jane Doe");
    check_in_guest(&hotel, "Bill Jones");

    // Print the hotel status
    print_hotel_status(&hotel);

    // Check out a guest
    check_out_guest(&hotel, 2);

    // Print the hotel status again
    print_hotel_status(&hotel);

    return 0;
}