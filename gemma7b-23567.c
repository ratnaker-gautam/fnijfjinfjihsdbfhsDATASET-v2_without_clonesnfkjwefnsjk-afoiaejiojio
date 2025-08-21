//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the number of rooms in the hotel
#define NUM_ROOMS 100

// Define the room status
#define AVAILABLE 0
#define OCCUPIED 1
#define DIRTY 2

// Define the room type
#define STANDARD 0
#define DELUXE 1
#define SUITE 2

// Define the customer status
#define CHECKED_IN 0
#define CHECKED_OUT 1

// Define the reservation status
#define PENDING 0
#define CONFIRMED 1
#define CANCELLED 2

// Structure to store room information
typedef struct Room {
    int room_no;
    int status;
    int type;
    char customer_name[50];
    char customer_address[100];
} Room;

// Function to check if a room is available
int is_room_available(int room_no) {
    Room room;

    // Iterate over all rooms to find the room with the given number
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (room.room_no == room_no) {
            return room.status == AVAILABLE;
        }
    }

    // Room not found
    return 0;
}

// Function to book a room
int book_room(int room_no, char *customer_name, char *customer_address) {
    Room room;

    // Iterate over all rooms to find the room with the given number
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (room.room_no == room_no) {
            // If the room is available, book it
            if (room.status == AVAILABLE) {
                room.status = OCCUPIED;
                strcpy(room.customer_name, customer_name);
                strcpy(room.customer_address, customer_address);
                return 1;
            }
        }
    }

    // Room not found
    return 0;
}

// Function to check out a room
int check_out(int room_no) {
    Room room;

    // Iterate over all rooms to find the room with the given number
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (room.room_no == room_no) {
            // If the room is occupied, check it out
            if (room.status == OCCUPIED) {
                room.status = AVAILABLE;
                strcpy(room.customer_name, "");
                strcpy(room.customer_address, "");
                return 1;
            }
        }
    }

    // Room not found
    return 0;
}

// Function to list all available rooms
void list_available_rooms() {
    Room room;

    // Iterate over all rooms to find the available rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (room.status == AVAILABLE) {
            printf("Room No: %d\n", room.room_no);
        }
    }
}

// Function to list all customer reservations
void list_customer_reservations() {
    Room room;

    // Iterate over all rooms to find the occupied rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (room.status == OCCUPIED) {
            printf("Customer Name: %s\n", room.customer_name);
            printf("Customer Address: %s\n", room.customer_address);
        }
    }
}

int main() {
    // Create an array of rooms
    Room rooms[NUM_ROOMS];

    // Initialize the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].room_no = i + 1;
        rooms[i].status = AVAILABLE;
        rooms[i].type = STANDARD;
        strcpy(rooms[i].customer_name, "");
        strcpy(rooms[i].customer_address, "");
    }

    // Book a room
    book_room(10, "John Doe", "123 Main St.");

    // Check out a room
    check_out(10);

    // List all available rooms
    list_available_rooms();

    // List all customer reservations
    list_customer_reservations();

    return 0;
}