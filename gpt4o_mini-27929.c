//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100

typedef struct {
    int room_number;
    char guest_name[100];
    int is_occupied;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_occupied = 0; // initially all rooms are unoccupied
        strcpy(rooms[i].guest_name, ""); // no guests initially
    }
}

void display_rooms() {
    printf("\nRoom Number\tGuest Name\tOccupied Status\n");
    printf("--------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", 
               rooms[i].room_number, 
               rooms[i].is_occupied ? rooms[i].guest_name : "Vacant", 
               rooms[i].is_occupied ? "Yes" : "No");
    }
}

void check_in_guest() {
    int room_number;
    char guest_name[100];

    printf("Enter room number to check in (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (rooms[room_number - 1].is_occupied) {
        printf("Room %d is already occupied!\n", room_number);
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guest_name); // read with spaces

    rooms[room_number - 1].is_occupied = 1;
    strcpy(rooms[room_number - 1].guest_name, guest_name);
    printf("Guest %s checked into room %d successfully!\n", guest_name, room_number);
}

void check_out_guest() {
    int room_number;

    printf("Enter room number to check out (1-%d): ", MAX_ROOMS);
    scanf("%d", &room_number);

    if (room_number < 1 || room_number > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!rooms[room_number - 1].is_occupied) {
        printf("Room %d is already vacant!\n", room_number);
        return;
    }

    printf("Guest %s checked out from room %d successfully!\n", 
           rooms[room_number - 1].guest_name, room_number);
    rooms[room_number - 1].is_occupied = 0;
    strcpy(rooms[room_number - 1].guest_name, "");
}

void hotel_management_system() {
    int choice;

    while (1) {
        printf("\n----------- Hotel Management System -----------\n");
        printf("1. Display Rooms\n");
        printf("2. Check In Guest\n");
        printf("3. Check Out Guest\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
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
                printf("Exiting the Hotel Management System. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

int main() {
    initialize_rooms();
    hotel_management_system();
    return 0;
}