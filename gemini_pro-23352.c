//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000

typedef struct {
    int room_number;
    char *guest_name;
    char *guest_address;
    char *guest_phone;
    int num_nights;
    float total_cost;
} guest_t;

// Function to initialize the hotel management system
void init_hotel(guest_t *guests, int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        guests[i].room_number = i + 1;
        guests[i].guest_name = NULL;
        guests[i].guest_address = NULL;
        guests[i].guest_phone = NULL;
        guests[i].num_nights = 0;
        guests[i].total_cost = 0.0f;
    }
}

// Function to check in a guest
void check_in(guest_t *guests, int num_rooms, char *guest_name, char *guest_address, char *guest_phone, int num_nights) {
    // Find an empty room
    int room_number = -1;
    for (int i = 0; i < num_rooms; i++) {
        if (guests[i].guest_name == NULL) {
            room_number = i + 1;
            break;
        }
    }

    // If no empty room is found, print an error message
    if (room_number == -1) {
        printf("Sorry, no rooms are available.\n");
        return;
    }

    // Otherwise, check in the guest
    guests[room_number - 1].guest_name = strdup(guest_name);
    guests[room_number - 1].guest_address = strdup(guest_address);
    guests[room_number - 1].guest_phone = strdup(guest_phone);
    guests[room_number - 1].num_nights = num_nights;
    guests[room_number - 1].total_cost = num_nights * 100.0f;

    // Print a confirmation message
    printf("Guest %s has been checked in to room %d.\n", guest_name, room_number);
}

// Function to check out a guest
void check_out(guest_t *guests, int num_rooms, char *guest_name) {
    // Find the guest by name
    int room_number = -1;
    for (int i = 0; i < num_rooms; i++) {
        if (strcmp(guests[i].guest_name, guest_name) == 0) {
            room_number = i + 1;
            break;
        }
    }

    // If the guest is not found, print an error message
    if (room_number == -1) {
        printf("Sorry, no guest with that name is checked in.\n");
        return;
    }

    // Otherwise, check out the guest
    free(guests[room_number - 1].guest_name);
    free(guests[room_number - 1].guest_address);
    free(guests[room_number - 1].guest_phone);
    guests[room_number - 1].guest_name = NULL;
    guests[room_number - 1].guest_address = NULL;
    guests[room_number - 1].guest_phone = NULL;
    guests[room_number - 1].num_nights = 0;
    guests[room_number - 1].total_cost = 0.0f;

    // Print a confirmation message
    printf("Guest %s has been checked out of room %d.\n", guest_name, room_number);
}

// Function to print the hotel occupancy report
void print_occupancy_report(guest_t *guests, int num_rooms) {
    printf("Hotel Occupancy Report\n");
    printf("----------------------\n");
    printf("Room Number\tGuest Name\tTotal Cost\n");
    for (int i = 0; i < num_rooms; i++) {
        if (guests[i].guest_name != NULL) {
            printf("%d\t\t%s\t\t%.2f\n", guests[i].room_number, guests[i].guest_name, guests[i].total_cost);
        }
    }
}

// Main function
int main() {
    // Initialize the hotel management system
    guest_t guests[MAX_ROOMS];
    init_hotel(guests, MAX_ROOMS);

    // Check in some guests
    check_in(guests, MAX_ROOMS, "John Smith", "123 Main Street", "555-1212", 3);
    check_in(guests, MAX_ROOMS, "Jane Doe", "456 Elm Street", "555-1213", 2);
    check_in(guests, MAX_ROOMS, "Bill Jones", "789 Oak Street", "555-1214", 1);

    // Print the hotel occupancy report
    print_occupancy_report(guests, MAX_ROOMS);

    // Check out some guests
    check_out(guests, MAX_ROOMS, "John Smith");
    check_out(guests, MAX_ROOMS, "Jane Doe");

    // Print the hotel occupancy report again
    print_occupancy_report(guests, MAX_ROOMS);

    return 0;
}