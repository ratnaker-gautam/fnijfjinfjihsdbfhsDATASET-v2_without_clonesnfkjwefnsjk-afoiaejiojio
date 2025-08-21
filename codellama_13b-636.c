//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Struct for holding information about a hotel room
struct HotelRoom {
    int room_number;
    int guest_id;
    char room_type[10];
    int room_rate;
};

// Struct for holding information about a hotel guest
struct HotelGuest {
    int guest_id;
    char guest_name[50];
    char guest_address[100];
    char guest_phone[15];
};

// Function to check if a room is available
int is_room_available(struct HotelRoom* room, int room_number) {
    for (int i = 0; i < 10; i++) {
        if (room[i].room_number == room_number) {
            return 0;
        }
    }
    return 1;
}

// Function to check if a guest is already registered
int is_guest_registered(struct HotelGuest* guest, int guest_id) {
    for (int i = 0; i < 10; i++) {
        if (guest[i].guest_id == guest_id) {
            return 0;
        }
    }
    return 1;
}

// Function to register a guest
void register_guest(struct HotelGuest* guest, int guest_id, char* guest_name, char* guest_address, char* guest_phone) {
    for (int i = 0; i < 10; i++) {
        if (guest[i].guest_id == 0) {
            guest[i].guest_id = guest_id;
            strcpy(guest[i].guest_name, guest_name);
            strcpy(guest[i].guest_address, guest_address);
            strcpy(guest[i].guest_phone, guest_phone);
            break;
        }
    }
}

// Function to check out a guest
void check_out(struct HotelGuest* guest, int guest_id) {
    for (int i = 0; i < 10; i++) {
        if (guest[i].guest_id == guest_id) {
            guest[i].guest_id = 0;
            strcpy(guest[i].guest_name, "");
            strcpy(guest[i].guest_address, "");
            strcpy(guest[i].guest_phone, "");
            break;
        }
    }
}

// Function to display a list of guests
void display_guests(struct HotelGuest* guest) {
    for (int i = 0; i < 10; i++) {
        if (guest[i].guest_id != 0) {
            printf("Guest ID: %d\n", guest[i].guest_id);
            printf("Name: %s\n", guest[i].guest_name);
            printf("Address: %s\n", guest[i].guest_address);
            printf("Phone: %s\n", guest[i].guest_phone);
            printf("\n");
        }
    }
}

int main() {
    struct HotelRoom rooms[10];
    struct HotelGuest guests[10];
    int room_number, guest_id, room_rate;
    char guest_name[50], guest_address[100], guest_phone[15];

    // Initialize rooms and guests
    for (int i = 0; i < 10; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].guest_id = 0;
        strcpy(rooms[i].room_type, "single");
        rooms[i].room_rate = 100;

        guests[i].guest_id = 0;
        strcpy(guests[i].guest_name, "");
        strcpy(guests[i].guest_address, "");
        strcpy(guests[i].guest_phone, "");
    }

    // Ask for room number
    printf("Enter room number: ");
    scanf("%d", &room_number);

    // Check if room is available
    if (is_room_available(rooms, room_number) == 0) {
        printf("Room is not available\n");
        return 1;
    }

    // Ask for guest information
    printf("Enter guest information:\n");
    printf("Name: ");
    scanf("%s", guest_name);
    printf("Address: ");
    scanf("%s", guest_address);
    printf("Phone: ");
    scanf("%s", guest_phone);

    // Assign guest ID
    guest_id = rand() % 10000;

    // Register guest
    register_guest(guests, guest_id, guest_name, guest_address, guest_phone);

    // Assign room number
    rooms[room_number - 1].guest_id = guest_id;
    strcpy(rooms[room_number - 1].room_type, "single");

    // Display guests
    display_guests(guests);

    // Check out guest
    printf("Checking out guest...\n");
    check_out(guests, guest_id);

    // Display guests again
    display_guests(guests);

    return 0;
}