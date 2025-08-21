//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms in the hotel
#define MAX_ROOMS 100

// Define the maximum number of guests per room
#define MAX_GUESTS_PER_ROOM 4

// Define the room types
typedef enum {
    STANDARD,
    DELUXE,
    SUITE
} room_type;

// Define the guest types
typedef enum {
    ADULT,
    CHILD
} guest_type;

// Define the room status
typedef enum {
    VACANT,
    OCCUPIED,
    RESERVED
} room_status;

// Define the hotel structure
typedef struct {
    int room_number;
    room_type room_type;
    room_status room_status;
    int num_guests;
    guest_type guest_types[MAX_GUESTS_PER_ROOM];
    char guest_names[MAX_GUESTS_PER_ROOM][50];
    float room_rate;
    float total_charges;
} room;

// Define the hotel management system
typedef struct {
    room rooms[MAX_ROOMS];
    int num_rooms;
} hotel_management_system;

// Function to initialize the hotel management system
void initialize_hotel_management_system(hotel_management_system *hms) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hms->rooms[i].room_number = i + 1;
        hms->rooms[i].room_type = STANDARD;
        hms->rooms[i].room_status = VACANT;
        hms->rooms[i].num_guests = 0;
        hms->rooms[i].room_rate = 0.0;
        hms->rooms[i].total_charges = 0.0;
    }
    hms->num_rooms = MAX_ROOMS;
}

// Function to check in a guest
int check_in_guest(hotel_management_system *hms, int room_number, guest_type guest_type, char *guest_name) {
    // Check if the room is available
    if (hms->rooms[room_number - 1].room_status != VACANT) {
        return -1;
    }

    // Check if the number of guests is valid
    if (hms->rooms[room_number - 1].num_guests >= MAX_GUESTS_PER_ROOM) {
        return -2;
    }

    // Add the guest to the room
    hms->rooms[room_number - 1].guest_types[hms->rooms[room_number - 1].num_guests] = guest_type;
    strcpy(hms->rooms[room_number - 1].guest_names[hms->rooms[room_number - 1].num_guests], guest_name);
    hms->rooms[room_number - 1].num_guests++;

    // Update the room status
    hms->rooms[room_number - 1].room_status = OCCUPIED;

    // Calculate the room rate
    switch (hms->rooms[room_number - 1].room_type) {
        case STANDARD:
            hms->rooms[room_number - 1].room_rate = 100.0;
            break;
        case DELUXE:
            hms->rooms[room_number - 1].room_rate = 150.0;
            break;
        case SUITE:
            hms->rooms[room_number - 1].room_rate = 200.0;
            break;
    }

    // Calculate the total charges
    hms->rooms[room_number - 1].total_charges = hms->rooms[room_number - 1].room_rate * hms->rooms[room_number - 1].num_guests;

    return 0;
}

// Function to check out a guest
int check_out_guest(hotel_management_system *hms, int room_number) {
    // Check if the room is occupied
    if (hms->rooms[room_number - 1].room_status != OCCUPIED) {
        return -1;
    }

    // Update the room status
    hms->rooms[room_number - 1].room_status = VACANT;

    // Reset the number of guests
    hms->rooms[room_number - 1].num_guests = 0;

    // Reset the total charges
    hms->rooms[room_number - 1].total_charges = 0.0;

    return 0;
}

// Function to reserve a room
int reserve_room(hotel_management_system *hms, int room_number) {
    // Check if the room is available
    if (hms->rooms[room_number - 1].room_status != VACANT) {
        return -1;
    }

    // Update the room status
    hms->rooms[room_number - 1].room_status = RESERVED;

    return 0;
}

// Function to cancel a reservation
int cancel_reservation(hotel_management_system *hms, int room_number) {
    // Check if the room is reserved
    if (hms->rooms[room_number - 1].room_status != RESERVED) {
        return -1;
    }

    // Update the room status
    hms->rooms[room_number - 1].room_status = VACANT;

    return 0;
}

// Function to print the hotel management system
void print_hotel_management_system(hotel_management_system *hms) {
    for (int i = 0; i < hms->num_rooms; i++) {
        printf("Room %d:\n", hms->rooms[i].room_number);
        printf("Room type: %s\n", hms->rooms[i].room_type == STANDARD ? "Standard" : hms->rooms[i].room_type == DELUXE ? "Deluxe" : "Suite");
        printf("Room status: %s\n", hms->rooms[i].room_status == VACANT ? "Vacant" : hms->rooms[i].room_status == OCCUPIED ? "Occupied" : "Reserved");
        printf("Number of guests: %d\n", hms->rooms[i].num_guests);
        for (int j = 0; j < hms->rooms[i].num_guests; j++) {
            printf("Guest %d:\n", j + 1);
            printf("Guest type: %s\n", hms->rooms[i].guest_types[j] == ADULT ? "Adult" : "Child");
            printf("Guest name: %s\n", hms->rooms[i].guest_names[j]);
        }
        printf("Room rate: %.2f\n", hms->rooms[i].room_rate);
        printf("Total charges: %.2f\n", hms->rooms[i].total_charges);
        printf("\n");
    }
}

// Main function
int main() {
    // Create a hotel management system
    hotel_management_system hms;

    // Initialize the hotel management system
    initialize_hotel_management_system(&hms);

    // Check in a guest
    check_in_guest(&hms, 1, ADULT, "John Doe");

    // Check in another guest
    check_in_guest(&hms, 2, CHILD, "Jane Doe");

    // Reserve a room
    reserve_room(&hms, 3);

    // Cancel a reservation
    cancel_reservation(&hms, 3);

    // Check out a guest
    check_out_guest(&hms, 1);

    // Print the hotel management system
    print_hotel_management_system(&hms);

    return 0;
}