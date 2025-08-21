//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20
#define MIN_NIGHTS 1
#define MAX_NIGHTS 30

// Structure to store guest information
typedef struct {
    char name[50];
    char email[50];
    int checkin_date;
    int checkout_date;
    int num_nights;
} guest_t;

// Structure to store room information
typedef struct {
    char name[50];
    int num_guests;
    int availability;
} room_t;

// Global variables
guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];
int num_guests = 0;
int num_rooms = 0;
int total_revenue = 0;
int total_occupancy = 0;

// Function to check if a room is available
int is_room_available(room_t *room) {
    if (room->availability == 1) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if a guest has checked in
int has_guest_checked_in(guest_t *guest) {
    if (guest->checkin_date != 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if a guest has checked out
int has_guest_checked_out(guest_t *guest) {
    if (guest->checkout_date != 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to calculate total revenue for a given night
int calculate_revenue(int night) {
    int i;
    int j;
    int revenue = 0;
    for (i = 0; i < num_guests; i++) {
        if (has_guest_checked_in(guests + i)) {
            for (j = 0; j < num_rooms; j++) {
                if (is_room_available(rooms + j)) {
                    revenue += (guests[i].num_nights * rooms[j].availability * 100);
                }
            }
        }
    }
    return revenue;
}

// Function to calculate total occupancy for a given night
int calculate_occupancy(int night) {
    int i;
    int j;
    int occupancy = 0;
    for (i = 0; i < num_guests; i++) {
        if (has_guest_checked_in(guests + i)) {
            for (j = 0; j < num_rooms; j++) {
                if (is_room_available(rooms + j)) {
                    occupancy += (guests[i].num_nights * rooms[j].availability);
                }
            }
        }
    }
    return occupancy;
}

// Main function
int main() {
    // Initialize guest and room information
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].email[0] = '\0';
        guests[i].checkin_date = 0;
        guests[i].checkout_date = 0;
        guests[i].num_nights = 0;
    }
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].name[0] = '\0';
        rooms[i].num_guests = 0;
        rooms[i].availability = 1;
    }

    // Loop through each night from 1 to 30
    for (int night = 1; night <= 30; night++) {
        // Calculate total revenue for the night
        total_revenue += calculate_revenue(night);

        // Calculate total occupancy for the night
        total_occupancy += calculate_occupancy(night);
    }

    // Print final statistics
    printf("Total revenue: %d\n", total_revenue);
    printf("Total occupancy: %d\n", total_occupancy);

    return 0;
}