//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 1000

// Define the room types
typedef enum {
    STANDARD,
    DELUXE,
    SUITE
} room_type;

// Define the guest status
typedef enum {
    CHECKED_IN,
    CHECKED_OUT
} guest_status;

// Define the room structure
typedef struct {
    int room_number;
    room_type type;
    int price;
    guest_status status;
} room;

// Define the guest structure
typedef struct {
    int guest_id;
    char *name;
    char *address;
    char *phone_number;
    char *email_address;
    room *room;
} guest;

// Create an array of rooms
room rooms[MAX_ROOMS];

// Create an array of guests
guest guests[MAX_GUESTS];

// Initialize the hotel management system
void init_hotel() {
    // Initialize the rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].type = STANDARD;
        rooms[i].price = 100;
        rooms[i].status = CHECKED_OUT;
    }

    // Initialize the guests
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].guest_id = i + 1;
        guests[i].name = NULL;
        guests[i].address = NULL;
        guests[i].phone_number = NULL;
        guests[i].email_address = NULL;
        guests[i].room = NULL;
    }
}

// Check in a guest
void check_in_guest(guest *guest) {
    // Find an available room
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].status == CHECKED_OUT) {
            // Assign the room to the guest
            guest->room = &rooms[i];

            // Update the room status
            rooms[i].status = CHECKED_IN;

            // Break out of the loop
            break;
        }
    }
}

// Check out a guest
void check_out_guest(guest *guest) {
    // Update the room status
    guest->room->status = CHECKED_OUT;

    // Set the guest's room to NULL
    guest->room = NULL;
}

// Find a guest by ID
guest *find_guest_by_id(int guest_id) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].guest_id == guest_id) {
            return &guests[i];
        }
    }

    return NULL;
}

// Find a room by number
room *find_room_by_number(int room_number) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_number == room_number) {
            return &rooms[i];
        }
    }

    return NULL;
}

// Print the hotel status
void print_hotel_status() {
    printf("Hotel Status\n");
    printf("---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    printf("| Room Number | Room Type | Price | Guest ID | Guest Name | Guest Address | Guest Phone Number | Guest Email Address | Room Status |\n");
    printf("---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("| %d | %s | %d | %d | %s | %s | %s | %s | %s |\n", rooms[i].room_number, rooms[i].type == STANDARD ? "STANDARD" : rooms[i].type == DELUXE ? "DELUXE" : "SUITE", rooms[i].price, rooms[i].status == CHECKED_IN ? guests[i].guest_id : 0, rooms[i].status == CHECKED_IN ? guests[i].name : "N/A", rooms[i].status == CHECKED_IN ? guests[i].address : "N/A", rooms[i].status == CHECKED_IN ? guests[i].phone_number : "N/A", rooms[i].status == CHECKED_IN ? guests[i].email_address : "N/A", rooms[i].status == CHECKED_IN ? "CHECKED_IN" : "CHECKED_OUT");
    }
    printf("---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------\n");
}

// Main function
int main() {
    // Initialize the hotel management system
    init_hotel();

    // Create a guest
    guest guest1;
    guest1.guest_id = 1;
    guest1.name = "John Doe";
    guest1.address = "123 Main Street";
    guest1.phone_number = "123-456-7890";
    guest1.email_address = "john.doe@example.com";

    // Check in the guest
    check_in_guest(&guest1);

    // Print the hotel status
    print_hotel_status();

    // Check out the guest
    check_out_guest(&guest1);

    // Print the hotel status
    print_hotel_status();

    return 0;
}