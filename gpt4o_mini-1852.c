//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int room_number;
    int is_booked;
    char guest_name[MAX_NAME_LENGTH];
} Room;

void initialize_rooms(Room rooms[], int total_rooms) {
    for (int i = 0; i < total_rooms; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_booked = 0; // Room is initially unbooked
        strcpy(rooms[i].guest_name, "");
    }
}

void display_available_rooms(Room rooms[], int total_rooms) {
    printf("Available Rooms:\n");
    for (int i = 0; i < total_rooms; i++) {
        if (rooms[i].is_booked == 0) {
            printf("Room %d\n", rooms[i].room_number);
        }
    }
}

void book_room(Room rooms[], int total_rooms) {
    int room_number;
    char guest_name[MAX_NAME_LENGTH];

    printf("Enter room number to book: ");
    scanf("%d", &room_number);
    room_number--; // Adjusting for 0-based indexing

    if (room_number >= 0 && room_number < total_rooms) {
        if (rooms[room_number].is_booked) {
            printf("Room %d is already booked.\n", rooms[room_number].room_number);
        } else {
            printf("Enter guest name: ");
            scanf("%s", guest_name);
            rooms[room_number].is_booked = 1;
            strcpy(rooms[room_number].guest_name, guest_name);
            printf("Room %d booked successfully for %s.\n", rooms[room_number].room_number, guest_name);
        }
    } else {
        printf("Invalid room number.\n");
    }
}

void checkout_room(Room rooms[], int total_rooms) {
    int room_number;

    printf("Enter room number to checkout: ");
    scanf("%d", &room_number);
    room_number--; // Adjusting for 0-based indexing

    if (room_number >= 0 && room_number < total_rooms) {
        if (!rooms[room_number].is_booked) {
            printf("Room %d is not booked.\n", rooms[room_number].room_number);
        } else {
            printf("Room %d checked out successfully for %s.\n", rooms[room_number].room_number, rooms[room_number].guest_name);
            rooms[room_number].is_booked = 0;
            strcpy(rooms[room_number].guest_name, "");
        }
    } else {
        printf("Invalid room number.\n");
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    int total_rooms = MAX_ROOMS;
    int choice;

    initialize_rooms(rooms, total_rooms);

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Checkout from a Room\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_available_rooms(rooms, total_rooms);
                break;
            case 2:
                book_room(rooms, total_rooms);
                break;
            case 3:
                checkout_room(rooms, total_rooms);
                break;
            case 4:
                printf("Exiting the program. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice. Please select again.\n");
        }
    }

    return 0;
}