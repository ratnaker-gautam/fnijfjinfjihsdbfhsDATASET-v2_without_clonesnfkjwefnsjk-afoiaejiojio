//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

typedef struct {
    int guest_id;
    char name[50];
    char email[50];
    int room_number;
    int check_in_time;
    int check_out_time;
    int bill_amount;
} guest_t;

typedef struct {
    int room_id;
    char room_name[50];
    int capacity;
    int occupied;
} room_t;

// Function to check if the room is available
int is_room_available(room_t *room) {
    return (room->occupied < room->capacity);
}

// Function to check if the guest has checked in
int is_guest_checked_in(guest_t *guest) {
    return (guest->check_in_time != 0);
}

// Function to check if the guest has checked out
int is_guest_checked_out(guest_t *guest) {
    return (guest->check_out_time != 0);
}

// Function to calculate the bill amount
int calculate_bill_amount(guest_t *guest) {
    int bill_amount = 0;
    if (is_guest_checked_in(guest)) {
        bill_amount = (guest->check_out_time - guest->check_in_time) * 24 * 60 * 60;
    }
    return bill_amount;
}

int main() {
    // Create an array to store the guests
    guest_t guests[MAX_GUESTS];

    // Create an array to store the rooms
    room_t rooms[MAX_ROOMS];

    // Initialize the arrays
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].guest_id = i + 1;
        strcpy(guests[i].name, "Guest");
        guests[i].email[0] = '\0';
        guests[i].room_number = 0;
        guests[i].check_in_time = 0;
        guests[i].check_out_time = 0;
        guests[i].bill_amount = 0;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_id = i + 1;
        strcpy(rooms[i].room_name, "Room");
        rooms[i].capacity = 10;
        rooms[i].occupied = 0;
    }

    // Loop to check if the guest has checked in and check if the room is available
    for (int i = 0; i < MAX_GUESTS; i++) {
        for (int j = 0; j < MAX_ROOMS; j++) {
            if (is_room_available(rooms + j) && is_guest_checked_in(guests + i)) {
                // Assign the guest to the room
                guests[i].room_number = rooms[j].room_id;
                rooms[j].occupied += 1;
                break;
            }
        }
    }

    // Loop to calculate the bill amount for each guest
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (is_guest_checked_out(guests + i)) {
            guests[i].bill_amount = calculate_bill_amount(guests + i);
        }
    }

    // Print the bill amounts for each guest
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].bill_amount > 0) {
            printf("Guest %d has a bill amount of %d\n", guests[i].guest_id, guests[i].bill_amount);
        }
    }

    return 0;
}