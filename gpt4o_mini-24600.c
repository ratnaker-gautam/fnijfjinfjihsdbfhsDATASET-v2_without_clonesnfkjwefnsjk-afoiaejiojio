//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 100

typedef struct {
    int room_number;
    char guest_name[MAX_NAME_LENGTH];
    int is_occupied;
} Room;

Room hotel_rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel_rooms[i].room_number = i + 1;
        hotel_rooms[i].is_occupied = 0;
        strcpy(hotel_rooms[i].guest_name, "");
    }
}

void display_rooms() {
    printf("\nRoom Number\tGuest Name\tStatus\n");
    printf("=========================================\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", hotel_rooms[i].room_number, 
                hotel_rooms[i].guest_name, 
                hotel_rooms[i].is_occupied ? "Occupied" : "Available");
    }
}

void check_in_guest() {
    int room_number;
    char guest_name[MAX_NAME_LENGTH];

    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    room_number--; // Adjusting for zero-based index

    if (room_number < 0 || room_number >= MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    
    if (hotel_rooms[room_number].is_occupied) {
        printf("Room %d is already occupied.\n", room_number + 1);
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]s", guest_name); // Allows for spaces in names

    hotel_rooms[room_number].is_occupied = 1;
    strcpy(hotel_rooms[room_number].guest_name, guest_name);
    printf("Successfully checked in %s to room %d.\n", guest_name, room_number + 1);
}

void check_out_guest() {
    int room_number;

    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);
    room_number--; // Adjusting for zero-based index

    if (room_number < 0 || room_number >= MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    
    if (!hotel_rooms[room_number].is_occupied) {
        printf("Room %d is already available.\n", room_number + 1);
        return;
    }

    printf("Successfully checked out %s from room %d.\n", hotel_rooms[room_number].guest_name, room_number + 1);
    hotel_rooms[room_number].is_occupied = 0;
    strcpy(hotel_rooms[room_number].guest_name, "");
}

void display_menu() {
    printf("\n1. Display Rooms\n");
    printf("2. Check In Guest\n");
    printf("3. Check Out Guest\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    initialize_rooms();
    int choice;

    do {
        display_menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                display_rooms();
                break;
            case 2:
                check_in_guest();
                break;
            case 3:
                check_out_guest();
                break;
            case 4:
                printf("Exiting the hotel management system. Have a great day!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}