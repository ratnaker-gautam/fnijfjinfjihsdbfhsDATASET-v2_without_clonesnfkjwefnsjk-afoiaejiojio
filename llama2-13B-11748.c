//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 10

// Structure to store guest information
typedef struct {
    char name[50];
    char room_no[10];
    int check_in_time;
    int check_out_time;
} guest_t;

// Structure to store room information
typedef struct {
    char room_no[10];
    int capacity;
    int occupied;
} room_t;

// Function to create a new guest
void create_guest(guest_t *g) {
    printf("Enter guest name: ");
    scanf("%s", g->name);
    printf("Enter room number: ");
    scanf("%s", g->room_no);
    g->check_in_time = time(NULL);
}

// Function to check out a guest
void check_out(guest_t *g) {
    g->check_out_time = time(NULL);
}

// Function to check if a room is available
int is_room_available(room_t *r) {
    return r->occupied < r->capacity;
}

// Function to book a room
void book_room(room_t *r) {
    if (is_room_available(r)) {
        r->occupied++;
    } else {
        printf("Sorry, no rooms available\n");
    }
}

// Function to display guest information
void display_guests(guest_t *guests) {
    int i;
    for (i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] != '\0') {
            printf("%d. %s (%s) - Checked in at %d, checking out at %d\n", i + 1, guests[i].name, guests[i].room_no, guests[i].check_in_time, guests[i].check_out_time);
        }
    }
}

// Function to display room information
void display_rooms(room_t *rooms) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_no[0] != '\0') {
            printf("%d. %s - Capacity: %d, Occupied: %d\n", i + 1, rooms[i].room_no, rooms[i].capacity, rooms[i].occupied);
        }
    }
}

int main() {
    // Array to store guest information
    guest_t guests[MAX_GUESTS];

    // Array to store room information
    room_t rooms[MAX_ROOMS];

    // Initialize guest and room arrays
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_no[0] = '\0';
        guests[i].check_in_time = 0;
        guests[i].check_out_time = 0;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_no[0] = '\0';
        rooms[i].capacity = 0;
        rooms[i].occupied = 0;
    }

    // Main loop
    while (1) {
        // Display current guests and rooms
        display_guests(guests);
        display_rooms(rooms);

        // Get input from user
        printf("Enter guest information (Enter -1 to exit): ");
        int choice = scanf("%d", &guests[0].name[0]);

        if (choice == -1) {
            break;
        }

        // Create a new guest
        if (choice == 1) {
            create_guest(&guests[0]);
        }

        // Check out a guest
        if (choice == 2) {
            check_out(&guests[0]);
        }

        // Book a room
        if (choice == 3) {
            book_room(&rooms[0]);
        }
    }

    return 0;
}