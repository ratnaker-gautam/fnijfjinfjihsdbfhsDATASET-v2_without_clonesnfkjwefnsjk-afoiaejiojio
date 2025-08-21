//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int room_number;
    int is_available;
    char guest_name[MAX_NAME_LEN];
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_available = 1; // All rooms are available initially
        strcpy(rooms[i].guest_name, ""); // No guest assigned
    }
}

void display_available_rooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].is_available) {
            printf("Room Number: %d\n", rooms[i].room_number);
        }
    }
}

void book_room() {
    int room_number;
    char guest_name[MAX_NAME_LEN];

    printf("Enter the room number to book: ");
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (!rooms[room_number - 1].is_available) {
        printf("Sorry, Room %d is already booked.\n", room_number);
        return;
    }

    printf("Enter guest name: ");
    scanf("%s", guest_name);
    
    rooms[room_number - 1].is_available = 0; // Mark room as booked
    strcpy(rooms[room_number - 1].guest_name, guest_name);
    
    printf("Room %d has been successfully booked for %s!\n", room_number, guest_name);
}

void check_out() {
    int room_number;

    printf("Enter the room number to check out: ");
    scanf("%d", &room_number);
    
    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (rooms[room_number - 1].is_available) {
        printf("Room %d is already available. Cannot check out.\n", room_number);
        return;
    }

    printf("Checking out from Room %d, Goodbye %s!\n", room_number, rooms[room_number - 1].guest_name);
    
    rooms[room_number - 1].is_available = 1; // Mark room as available
    strcpy(rooms[room_number - 1].guest_name, ""); // Clear guest name
}

void view_bookings() {
    printf("\nCurrent Booked Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_available) {
            printf("Room Number: %d, Guest Name: %s\n", rooms[i].room_number, rooms[i].guest_name);
        }
    }
}

void display_menu() {
    printf("\n=== Hotel Management System ===\n");
    printf("1. View Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Check Out\n");
    printf("4. View Current Bookings\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

int main() {
    printf("Welcome to the Hotel Management System!\n");
    initialize_rooms();

    int option;
    do {
        display_menu();
        scanf("%d", &option);
        
        switch(option) {
            case 1:
                display_available_rooms();
                break;
            case 2:
                book_room();
                break;
            case 3:
                check_out();
                break;
            case 4:
                view_bookings();
                break;
            case 5:
                printf("Thank you for using the Hotel Management System. Goodbye!\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    } while (option != 5);
    
    return 0;
}