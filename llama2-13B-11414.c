//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Structure to store hotel information
typedef struct {
    int num_rooms;
    int num_guests;
    int available_rooms;
    int occupied_rooms;
} hotel_info_t;

// Function to initialize hotel information
void init_hotel(hotel_info_t *hotel) {
    hotel->num_rooms = 10;
    hotel->num_guests = 0;
    hotel->available_rooms = 10;
    hotel->occupied_rooms = 0;
}

// Function to check if a room is available
int is_room_available(hotel_info_t *hotel, int room_number) {
    if (room_number < 0 || room_number >= hotel->num_rooms) {
        return 0;
    }

    if (hotel->available_rooms <= 0) {
        return 0;
    }

    if (hotel->occupied_rooms & (1 << room_number)) {
        return 0;
    }

    return 1;
}

// Function to check in a guest
void check_in(hotel_info_t *hotel, int room_number) {
    if (!is_room_available(hotel, room_number)) {
        printf("Room %d is not available\n", room_number);
        return;
    }

    hotel->num_guests++;
    hotel->available_rooms--;
    hotel->occupied_rooms |= (1 << room_number);

    printf("Room %d is occupied by guest %d\n", room_number, hotel->num_guests);
}

// Function to check out a guest
void check_out(hotel_info_t *hotel, int room_number) {
    if (!(hotel->occupied_rooms & (1 << room_number))) {
        printf("Room %d is not occupied\n", room_number);
        return;
    }

    hotel->num_guests--;
    hotel->available_rooms++;
    hotel->occupied_rooms &= ~(1 << room_number);

    printf("Room %d is vacant again\n", room_number);
}

// Function to display hotel information
void display_hotel_info(hotel_info_t *hotel) {
    printf("Hotel Information:\n");
    printf("Num Rooms: %d\n", hotel->num_rooms);
    printf("Num Guests: %d\n", hotel->num_guests);
    printf("Available Rooms: %d\n", hotel->available_rooms);
    printf("Occupied Rooms: %d\n", hotel->occupied_rooms);
}

// Main function
int main() {
    hotel_info_t hotel;

    init_hotel(&hotel);

    // Check in some guests
    check_in(&hotel, 1);
    check_in(&hotel, 2);
    check_in(&hotel, 3);

    // Display hotel information
    display_hotel_info(&hotel);

    // Check out a guest
    check_out(&hotel, 2);

    // Display hotel information again
    display_hotel_info(&hotel);

    return 0;
}