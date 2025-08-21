//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

typedef struct {
    char name[50];
    int num_nights;
    int room_no;
} guest_info_t;

typedef struct {
    char name[20];
    int num_guests;
} room_info_t;

// Global variables
guest_info_t guests[MAX_GUESTS];
room_info_t rooms[MAX_ROOMS];
int current_guest = 0;
int current_room = 0;

// Function to check if a room is available
int is_room_available(int room_no) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (rooms[room_no].num_guests == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a guest is checked in
int is_guest_checked_in(int guest_no) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (guests[guest_no].room_no == i) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a room is clean
int is_room_clean(int room_no) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (rooms[room_no].num_guests > 0) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a guest has checked out
int is_guest_checked_out(int guest_no) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (guests[guest_no].room_no == i && guests[guest_no].num_nights == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a room is available and clean
int is_room_available_clean(int room_no) {
    if (is_room_available(room_no) && is_room_clean(room_no)) {
        return 1;
    }
    return 0;
}

// Function to check if a guest is checked in and has not checked out
int is_guest_checked_in_not_checked_out(int guest_no) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (guests[guest_no].room_no == i && guests[guest_no].num_nights > 0) {
            return 1;
        }
    }
    return 0;
}

// Function to print the available rooms
void print_available_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (is_room_available_clean(i)) {
            printf("%d. %s (%d nights)\n", i + 1, rooms[i].name, rooms[i].num_guests);
        }
    }
}

// Function to print the checked in guests
void print_checked_in_guests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (is_guest_checked_in(i)) {
            printf("%d. %s (%d nights, in room %d)\n", i + 1, guests[i].name, guests[i].num_nights, guests[i].room_no);
        }
    }
}

// Function to print the checked out guests
void print_checked_out_guests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (is_guest_checked_out(i)) {
            printf("%d. %s (%d nights, in room %d)\n", i + 1, guests[i].name, guests[i].num_nights, guests[i].room_no);
        }
    }
}

// Function to check if a guest is a repeat customer
int is_repeat_customer(int guest_no) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name == guests[guest_no].name) {
            return 1;
        }
    }
    return 0;
}

int main() {
    // Initialize the guest and room information
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].num_nights = 0;
        guests[i].room_no = 0;
    }
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name[0] = '\0';
        rooms[i].num_guests = 0;
    }

    // Print the available rooms
    print_available_rooms();

    // Print the checked in guests
    print_checked_in_guests();

    // Print the checked out guests
    print_checked_out_guests();

    // Example usage
    int guest_no = 1;
    int room_no = 1;

    // Check if a room is available
    if (is_room_available_clean(room_no)) {
        // Check if the guest is a repeat customer
        if (is_repeat_customer(guest_no)) {
            // Give the guest a discount
            printf("Welcome back! We're offering a 10% discount for repeat customers. Your room rate is now $100 instead of $110.\n");
        } else {
            // Print the room information
            printf("Room %d is available. Would you like to book it?\n", room_no);
        }
    } else {
        // Print an error message
        printf("Sorry, Room %d is not available. Please try another room.\n", room_no);
    }

    return 0;
}