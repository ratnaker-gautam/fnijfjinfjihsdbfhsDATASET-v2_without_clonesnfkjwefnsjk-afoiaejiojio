//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Define room types
#define SINGLE 1
#define DOUBLE 2
#define SUITE 3

// Define room prices
#define SINGLE_PRICE 100
#define DOUBLE_PRICE 150
#define SUITE_PRICE 200

// Define number of rooms
#define NUM_ROOMS 10

// Define guest types
#define GUEST_ARRIVAL 1
#define GUEST_DEPARTURE 2

// Define guest data structure
typedef struct guest {
    int room_number;
    int room_type;
    char name[50];
    char address[100];
    char phone_number[20];
} guest;

// Define hotel data structure
typedef struct hotel {
    guest guests[NUM_ROOMS];
    int num_guests;
} hotel;

// Function to initialize hotel
void initialize_hotel(hotel *h) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        h->guests[i].room_number = 0;
        h->guests[i].room_type = 0;
        strcpy(h->guests[i].name, "");
        strcpy(h->guests[i].address, "");
        strcpy(h->guests[i].phone_number, "");
    }
    h->num_guests = 0;
}

// Function to add guest
void add_guest(hotel *h, guest *g) {
    // Find an empty room
    int room_number = 0;
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (h->guests[i].room_number == 0) {
            room_number = i + 1;
            break;
        }
    }

    // If no empty room found, return
    if (room_number == 0) {
        printf("No empty rooms available.\n");
        return;
    }

    // Add guest to room
    h->guests[room_number - 1] = *g;
    h->num_guests++;

    // Print guest information
    printf("Guest added:\n");
    printf("Room number: %d\n", room_number);
    printf("Name: %s\n", g->name);
    printf("Address: %s\n", g->address);
    printf("Phone number: %s\n", g->phone_number);
}

// Function to remove guest
void remove_guest(hotel *h, int room_number) {
    // Find guest in room
    int index = -1;
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (h->guests[i].room_number == room_number) {
            index = i;
            break;
        }
    }

    // If guest not found, return
    if (index == -1) {
        printf("Guest not found.\n");
        return;
    }

    // Remove guest from room
    h->guests[index].room_number = 0;
    h->guests[index].room_type = 0;
    strcpy(h->guests[index].name, "");
    strcpy(h->guests[index].address, "");
    strcpy(h->guests[index].phone_number, "");
    h->num_guests--;

    // Print guest information
    printf("Guest removed:\n");
    printf("Room number: %d\n", room_number);
    printf("Name: %s\n", h->guests[index].name);
    printf("Address: %s\n", h->guests[index].address);
    printf("Phone number: %s\n", h->guests[index].phone_number);
}

// Function to print hotel information
void print_hotel_info(hotel *h) {
    printf("Hotel information:\n");
    printf("Number of guests: %d\n", h->num_guests);
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (h->guests[i].room_number != 0) {
            printf("Room number: %d\n", h->guests[i].room_number);
            printf("Room type: ");
            switch (h->guests[i].room_type) {
                case SINGLE:
                    printf("Single\n");
                    break;
                case DOUBLE:
                    printf("Double\n");
                    break;
                case SUITE:
                    printf("Suite\n");
                    break;
            }
            printf("Guest name: %s\n", h->guests[i].name);
            printf("Guest address: %s\n", h->guests[i].address);
            printf("Guest phone number: %s\n", h->guests[i].phone_number);
            printf("\n");
        }
    }
}

// Main function
int main() {
    // Initialize hotel
    hotel h;
    initialize_hotel(&h);

    // Add guests
    guest g1 = {1, DOUBLE, "John Smith", "123 Main Street", "555-1212"};
    add_guest(&h, &g1);
    guest g2 = {2, SUITE, "Jane Doe", "456 Elm Street", "555-1213"};
    add_guest(&h, &g2);

    // Remove guest
    remove_guest(&h, 1);

    // Print hotel information
    print_hotel_info(&h);

    return 0;
}