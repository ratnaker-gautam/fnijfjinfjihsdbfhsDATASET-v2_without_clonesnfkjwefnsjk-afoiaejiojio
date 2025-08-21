//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20
#define MIN_NIGHTS 1
#define MAX_NIGHTS 30

typedef struct {
    char name[50];
    char room[20];
    int checkin;
    int checkout;
    int nights;
} guest_t;

typedef struct {
    char name[20];
    int capacity;
    int occupied;
} room_t;

// Global variables
guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

// Function declarations
void checkin_guest(guest_t *g);
void checkout_guest(guest_t *g);
void assign_room(guest_t *g);
void print_guest_list();
void print_room_list();

int main() {
    srand(time(NULL));

    // Initialize guest and room arrays
    for (int i = 0; i < MAX_GUESTS; i++) {
        strcpy(guests[i].name, "Guest");
        guests[i].checkin = 0;
        guests[i].checkout = 0;
        guests[i].nights = 0;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "Room");
        rooms[i].capacity = 0;
        rooms[i].occupied = 0;
    }

    // Loop until all guests have checked in and checked out
    while (1) {
        // Print current guest list and room list
        print_guest_list();
        print_room_list();

        // Get input for new guest
        printf("New guest name: ");
        fgets(guests[0].name, 50, stdin);

        // Check if the guest is already checked in
        for (int i = 0; i < MAX_GUESTS; i++) {
            if (strcmp(guests[i].name, guests[0].name) == 0) {
                printf("Error: Guest already checked in.\n");
                continue;
            }
        }

        // Assign a room to the new guest
        assign_room(guests);

        // Check if the guest has checked out
        for (int i = 0; i < MAX_GUESTS; i++) {
            if (guests[i].checkout > 0) {
                break;
            }
        }

        // If all guests have checked out, exit the loop
        if (guests[0].checkout > 0) {
            break;
        }
    }

    return 0;
}

// Function to checkin a guest
void checkin_guest(guest_t *g) {
    g->checkin = time(NULL);
    g->nights++;
}

// Function to checkout a guest
void checkout_guest(guest_t *g) {
    g->checkout = time(NULL);
    g->nights--;
}

// Function to assign a room to a guest
void assign_room(guest_t *g) {
    int i;

    // Find an available room
    for (i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].occupied == 0) {
            break;
        }
    }

    // Assign the room to the guest
    if (i == MAX_ROOMS) {
        printf("Error: No available rooms left.\n");
    } else {
        strcpy(g->room, rooms[i].name);
        rooms[i].occupied = 1;
    }
}

// Function to print the guest list
void print_guest_list() {
    int i;

    for (i = 0; i < MAX_GUESTS; i++) {
        printf("%d. %s (%s, %d-%d)\n", i + 1, guests[i].name, guests[i].room, guests[i].checkin, guests[i].checkout);
    }
}

// Function to print the room list
void print_room_list() {
    int i;

    for (i = 0; i < MAX_ROOMS; i++) {
        printf("%d. %s (%d occupied)\n", i + 1, rooms[i].name, rooms[i].occupied);
    }
}