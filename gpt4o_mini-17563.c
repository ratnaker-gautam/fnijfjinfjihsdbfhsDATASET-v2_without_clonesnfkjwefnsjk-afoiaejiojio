//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int room_number;
    char guest_name[NAME_LENGTH];
    int is_available;
} Room;

Room hotel_rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel_rooms[i].room_number = i + 1;
        hotel_rooms[i].is_available = 1; // all rooms are initially available
        strcpy(hotel_rooms[i].guest_name, "");
    }
}

void display_rooms() {
    printf("\nRoom Number\tGuest Name\tAvailability\n");
    printf("--------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", 
               hotel_rooms[i].room_number, 
               strlen(hotel_rooms[i].guest_name) > 0 ? hotel_rooms[i].guest_name : "None", 
               hotel_rooms[i].is_available ? "Available" : "Booked");
    }
}

void book_room() {
    int room_number;
    char guest[NAME_LENGTH];

    printf("Enter Room Number to Book (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel_rooms[room_number - 1].is_available) {
        printf("Room %d is already booked by %s!\n", room_number, hotel_rooms[room_number - 1].guest_name);
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guest); // read string with spaces

    hotel_rooms[room_number - 1].is_available = 0;
    strcpy(hotel_rooms[room_number - 1].guest_name, guest);
    printf("Room %d successfully booked for %s.\n", room_number, guest);
}

void checkout_room() {
    int room_number;

    printf("Enter Room Number to Checkout (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel_rooms[room_number - 1].is_available) {
        printf("Room %d is already available!\n", room_number);
        return;
    }

    printf("Checking out room %d which was booked by %s.\n", room_number, hotel_rooms[room_number - 1].guest_name);
    hotel_rooms[room_number - 1].is_available = 1;
    strcpy(hotel_rooms[room_number - 1].guest_name, "");
    printf("Room %d checked out successfully.\n", room_number);
}

void hotel_menu() {
    int choice;
    do {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Checkout Room\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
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
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 4);
}

int main() {
    initialize_rooms();
    hotel_menu();
    return 0;
}