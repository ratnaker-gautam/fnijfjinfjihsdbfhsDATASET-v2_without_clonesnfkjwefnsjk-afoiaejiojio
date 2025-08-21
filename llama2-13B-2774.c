//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

// Structure to store guest information
typedef struct {
    char name[50];
    char email[50];
    int checkin_date;
    int checkout_date;
    bool is_paid;
} guest_t;

// Structure to store room information
typedef struct {
    char name[50];
    int capacity;
    int current_occupancy;
} room_t;

// Function to create a new guest
void create_guest(guest_t *g) {
    // Initialize guest structures
    g->name[0] = '\0';
    g->email[0] = '\0';
    g->checkin_date = 0;
    g->checkout_date = 0;
    g->is_paid = false;
}

// Function to create a new room
void create_room(room_t *r) {
    // Initialize room structures
    r->name[0] = '\0';
    r->capacity = 0;
    r->current_occupancy = 0;
}

// Function to check if a room is available
bool is_room_available(room_t *r) {
    return r->current_occupancy < r->capacity;
}

// Function to check if a guest has checked in
bool is_guest_checked_in(guest_t *g) {
    return g->checkin_date != 0;
}

// Function to check if a guest has checked out
bool is_guest_checked_out(guest_t *g) {
    return g->checkout_date != 0;
}

// Function to update a guest's checkin date
void update_guest_checkin(guest_t *g) {
    g->checkin_date = time(NULL);
}

// Function to update a guest's checkout date
void update_guest_checkout(guest_t *g) {
    g->checkout_date = time(NULL);
}

// Function to update a room's occupancy
void update_room_occupancy(room_t *r, int num_guests) {
    r->current_occupancy += num_guests;
}

// Function to print a list of available rooms
void print_available_rooms(room_t *rooms, int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        if (is_room_available(rooms + i)) {
            printf("%d. %s (%d/%d)\n", i + 1, rooms[i].name, rooms[i].current_occupancy, rooms[i].capacity);
        }
    }
}

// Function to print a list of checked-in guests
void print_checked_in_guests(guest_t *guests, int num_guests) {
    for (int i = 0; i < num_guests; i++) {
        if (is_guest_checked_in(guests + i)) {
            printf("%d. %s (%d/%d)\n", i + 1, guests[i].name, guests[i].checkin_date, guests[i].checkout_date);
        }
    }
}

// Function to print a list of checked-out guests
void print_checked_out_guests(guest_t *guests, int num_guests) {
    for (int i = 0; i < num_guests; i++) {
        if (is_guest_checked_out(guests + i)) {
            printf("%d. %s (%d/%d)\n", i + 1, guests[i].name, guests[i].checkin_date, guests[i].checkout_date);
        }
    }
}

int main() {
    // Create a list of rooms
    room_t rooms[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; i++) {
        create_room(rooms + i);
    }

    // Create a list of guests
    guest_t guests[MAX_GUESTS];
    for (int i = 0; i < MAX_GUESTS; i++) {
        create_guest(guests + i);
    }

    // Print available rooms
    print_available_rooms(rooms, MAX_ROOMS);

    // Print checked-in guests
    print_checked_in_guests(guests, MAX_GUESTS);

    // Print checked-out guests
    print_checked_out_guests(guests, MAX_GUESTS);

    return 0;
}