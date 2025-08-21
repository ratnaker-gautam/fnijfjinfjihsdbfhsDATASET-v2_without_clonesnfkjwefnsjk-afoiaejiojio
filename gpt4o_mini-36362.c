//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define NAME_LENGTH 50

typedef struct {
    int room_number;
    int is_available;
    char guest_name[NAME_LENGTH];
} Room;

Room hotel[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].room_number = i + 1;
        hotel[i].is_available = 1;
        strcpy(hotel[i].guest_name, "No Guest");
    }
}

void display_rooms() {
    printf("\nRoom Number\tAvailability\tGuest Name\n");
    printf("---------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", hotel[i].room_number, 
                hotel[i].is_available ? "Available" : "Not Available", 
                hotel[i].guest_name);
    }
}

void book_room() {
    int room_number;
    char guest_name[NAME_LENGTH];

    printf("Enter room number to book (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    room_number--; // Adjust for index

    if (room_number < 0 || room_number >= MAX_ROOMS) {
        printf("Invalid Room Number.\n");
        return;
    }

    if (hotel[room_number].is_available) {
        printf("Enter guest name: ");
        scanf(" %[^\n]", guest_name); // Read string with spaces
        hotel[room_number].is_available = 0; // Mark room as unavailable
        strcpy(hotel[room_number].guest_name, guest_name);
        printf("Room %d successfully booked for %s.\n", hotel[room_number].room_number, guest_name);
    } else {
        printf("Sorry, room %d is already booked by %s.\n", hotel[room_number].room_number, hotel[room_number].guest_name);
    }
}

void checkout_room() {
    int room_number;

    printf("Enter room number to check out (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    room_number--; // Adjust for index

    if (room_number < 0 || room_number >= MAX_ROOMS) {
        printf("Invalid Room Number.\n");
        return;
    }

    if (!hotel[room_number].is_available) {
        printf("Room %d checked out successfully. Guest: %s\n", hotel[room_number].room_number, hotel[room_number].guest_name);
        hotel[room_number].is_available = 1; // Mark room as available
        strcpy(hotel[room_number].guest_name, "No Guest");
    } else {
        printf("Room %d is already available for booking.\n", hotel[room_number].room_number);
    }
}

void menu() {
    int choice;

    do {
        printf("\n=== Hotel Management System ===\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Check Out Room\n");
        printf("4. Exit\n");
        printf("Select option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                display_rooms();
                break;
            case 2:
                book_room();
                break;
            case 3:
                checkout_room();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 4);
}

int main() {
    initialize_rooms();
    menu();
    return 0;
}