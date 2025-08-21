//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 50

// Structure to store hotel information
typedef struct {
    int num_rooms;
    int num_guests;
    int available_rooms;
    int available_guests;
    struct {
        int room_number;
        int guest_name[MAX_GUESTS];
    } rooms[MAX_ROOMS];
} hotel_info_t;

// Function to create a new hotel
void create_hotel(hotel_info_t *hotel) {
    int i;

    // Initialize hotel information
    hotel->num_rooms = 0;
    hotel->num_guests = 0;
    hotel->available_rooms = MAX_ROOMS;
    hotel->available_guests = MAX_GUESTS;

    // Allocate memory for rooms
    for (i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].room_number = i + 1;
        hotel->rooms[i].guest_name[0] = NULL;
    }
}

// Function to check availability of rooms and guests
int check_availability(hotel_info_t *hotel) {
    int i, j;

    // Check availability of rooms
    for (i = 0; i < MAX_ROOMS; i++) {
        if (hotel->rooms[i].guest_name[0] != NULL) {
            // Room is occupied, check if there are any available guests
            for (j = 0; j < MAX_GUESTS; j++) {
                if (hotel->rooms[i].guest_name[j] == NULL) {
                    // Guest is available, return 1 (true)
                    return 1;
                }
            }
            // All guests are occupied, return 0 (false)
            return 0;
        }
    }

    // All rooms are available, return 1 (true)
    return 1;
}

// Function to check in a guest
void check_in(hotel_info_t *hotel, int room_number, char *guest_name) {
    int i;

    // Check if room is available
    if (hotel->rooms[room_number - 1].guest_name[0] == NULL) {
        // Room is available, assign guest to room
        hotel->rooms[room_number - 1].guest_name[0] = guest_name;
        hotel->available_guests--;
    } else {
        // Room is occupied, return error message
        printf("Error: Room %d is already occupied\n", room_number);
        return;
    }

    // Check if there are any available rooms
    if (check_availability(hotel) == 0) {
        // No available rooms, return error message
        printf("Error: No available rooms\n");
        return;
    }
}

// Function to check out a guest
void check_out(hotel_info_t *hotel, int room_number) {
    int i;

    // Check if guest is checked in
    if (hotel->rooms[room_number - 1].guest_name[0] != NULL) {
        // Guest is checked in, remove from list
        for (i = 0; i < MAX_GUESTS; i++) {
            if (hotel->rooms[room_number - 1].guest_name[i] == NULL) {
                break;
            }
        }
        hotel->rooms[room_number - 1].guest_name[i] = NULL;
        hotel->available_guests++;
    } else {
        // Guest is not checked in, return error message
        printf("Error: Guest is not checked in\n");
        return;
    }

    // Check if there are any available rooms
    if (check_availability(hotel) == 0) {
        // No available rooms, return error message
        printf("Error: No available rooms\n");
        return;
    }
}

// Function to display hotel information
void display_hotel(hotel_info_t *hotel) {
    int i;

    printf("Hotel Information:\n");
    printf("Num Rooms: %d\n", hotel->num_rooms);
    printf("Num Guests: %d\n", hotel->num_guests);
    printf("Available Rooms: %d\n", hotel->available_rooms);
    printf("Available Guests: %d\n", hotel->available_guests);

    for (i = 0; i < MAX_ROOMS; i++) {
        if (hotel->rooms[i].guest_name[0] != NULL) {
            printf("Room %d: %s\n", i + 1, hotel->rooms[i].guest_name[0]);
        }
    }
}

int main() {
    hotel_info_t hotel;

    // Create a new hotel
    create_hotel(&hotel);

    // Check in a guest
    check_in(&hotel, 1, "John Doe");

    // Check out a guest
    check_out(&hotel, 1);

    // Display hotel information
    display_hotel(&hotel);

    return 0;
}