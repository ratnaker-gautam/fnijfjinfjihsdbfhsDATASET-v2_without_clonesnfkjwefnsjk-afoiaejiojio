//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants and variables
#define MAX_ROOMS 100
#define MAX_GUESTS 50
#define ROOM_RATE 100
#define GUEST_RATE 50

typedef struct {
    char name[20];
    int age;
} guest_t;

typedef struct {
    char name[20];
    int num_guests;
    int capacity;
} room_t;

// Function declarations
void check_in(guest_t* guest);
void check_out(guest_t* guest);
void reserve_room(room_t* room, int num_guests);
void cancel_reservation(room_t* room);
void display_rooms(room_t* rooms);
void display_guests(guest_t* guests);

// Function implementations
void check_in(guest_t* guest) {
    printf("Welcome, %s! Checking in...\n", guest->name);
}

void check_out(guest_t* guest) {
    printf("Goodbye, %s! Checking out...\n", guest->name);
}

void reserve_room(room_t* room, int num_guests) {
    printf("Room %s is reserved for %d guests\n", room->name, num_guests);
}

void cancel_reservation(room_t* room) {
    printf("Reservation for Room %s has been canceled\n", room->name);
}

void display_rooms(room_t* rooms) {
    printf("Available rooms: \n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].num_guests < rooms[i].capacity) {
            printf("  - Room %s (%d guests)\n", rooms[i].name, rooms[i].num_guests);
        }
    }
}

void display_guests(guest_t* guests) {
    printf("Registered guests: \n");
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].age > 0) {
            printf("  - %s (%d years old)\n", guests[i].name, guests[i].age);
        }
    }
}

int main() {
    // Initialize guest and room structures
    guest_t guests[MAX_GUESTS];
    room_t rooms[MAX_ROOMS];

    // Populate guest and room structures
    for (int i = 0; i < MAX_GUESTS; i++) {
        strcpy(guests[i].name, "Guest ");
        guests[i].age = i % 2 == 0 ? 25 : 35;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "Room ");
        rooms[i].num_guests = 0;
        rooms[i].capacity = i % 2 == 0 ? 10 : 20;
    }

    // Main loop
    while (1) {
        // Display available rooms and guests
        display_rooms(rooms);
        display_guests(guests);

        // Take input from user
        printf("Enter room number or 'q' to quit: ");
        char input;
        scanf("%c", &input);

        // Process input
        if (input == 'q' || input == 'Q') {
            break;
        } else if (input >= '1' && input <= '9') {
            reserve_room(rooms + (input - '1'), 1);
        } else {
            printf("Invalid input. Try again.\n");
        }
    }

    // Print final message
    printf("Thank you for using our hotel management system!\n");

    return 0;
}