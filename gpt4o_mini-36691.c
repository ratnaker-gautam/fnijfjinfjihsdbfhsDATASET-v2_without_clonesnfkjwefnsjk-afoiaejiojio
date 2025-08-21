//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int room_number;
    char guest_name[NAME_LENGTH];
    int is_booked;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_booked = 0;
        strcpy(rooms[i].guest_name, "");
    }
}

void display_available_rooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].is_booked) {
            printf("Room %d\n", rooms[i].room_number);
        }
    }
}

void check_in() {
    int room_number;
    char guest_name[NAME_LENGTH];

    printf("Enter room number for check-in: ");
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (rooms[room_number - 1].is_booked) {
        printf("Room is already booked.\n");
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guest_name);

    rooms[room_number - 1].is_booked = 1;
    strcpy(rooms[room_number - 1].guest_name, guest_name);
    printf("Check-in successful for %s in room %d.\n", guest_name, room_number);
}

void check_out() {
    int room_number;

    printf("Enter room number for check-out: ");
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS || !rooms[room_number - 1].is_booked) {
        printf("Invalid room number or room is not booked.\n");
        return;
    }

    printf("Check-out successful for %s from room %d.\n", rooms[room_number - 1].guest_name, room_number);
    rooms[room_number - 1].is_booked = 0;
    strcpy(rooms[room_number - 1].guest_name, "");
}

void view_booked_rooms() {
    printf("\nBooked Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].is_booked) {
            printf("Room %d is booked by %s.\n", rooms[i].room_number, rooms[i].guest_name);
        }
    }
}

void menu() {
    int choice;
    do {
        printf("\nHotel Management System\n");
        printf("1. Display Available Rooms\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. View Booked Rooms\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_available_rooms();
                break;
            case 2:
                check_in();
                break;
            case 3:
                check_out();
                break;
            case 4:
                view_booked_rooms();
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);
}

int main() {
    initialize_rooms();
    menu();
    return 0;
}