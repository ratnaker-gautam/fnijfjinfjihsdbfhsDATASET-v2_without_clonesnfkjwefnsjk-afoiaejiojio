//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_NAME_LEN 50
#define MAX_ROOMS 10

typedef struct {
    int room_number;
    int is_available;
    char guest_name[MAX_NAME_LEN];
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int total_rooms;
} Hotel;

void initialize_hotel(Hotel *hotel) {
    hotel->total_rooms = MAX_ROOMS;
    for (int i = 0; i < hotel->total_rooms; i++) {
        hotel->rooms[i].room_number = i + 1;
        hotel->rooms[i].is_available = 1;  // All rooms are available initially
        hotel->rooms[i].guest_name[0] = '\0';  // No guest assigned initially
    }
}

void display_rooms(Hotel *hotel) {
    printf("Room Number\tAvailability\tGuest Name\n");
    for (int i = 0; i < hotel->total_rooms; i++) {
        printf("%d\t\t%s\t\t%s\n", 
            hotel->rooms[i].room_number, 
            hotel->rooms[i].is_available ? "Available" : "Not Available", 
            hotel->rooms[i].guest_name[0] ? hotel->rooms[i].guest_name : "None");
    }
}

int book_room(Hotel *hotel, const char *guest_name) {
    for (int i = 0; i < hotel->total_rooms; i++) {
        if (hotel->rooms[i].is_available) {
            hotel->rooms[i].is_available = 0;
            strncpy(hotel->rooms[i].guest_name, guest_name, MAX_NAME_LEN - 1);
            hotel->rooms[i].guest_name[MAX_NAME_LEN - 1] = '\0'; // Ensure null-termination
            return hotel->rooms[i].room_number;
        }
    }
    return -1; // No available rooms
}

void check_out(Hotel *hotel, int room_number) {
    if (room_number > 0 && room_number <= hotel->total_rooms) {
        hotel->rooms[room_number - 1].is_available = 1;
        hotel->rooms[room_number - 1].guest_name[0] = '\0'; // Clear guest name
        printf("Checked out from room %d.\n", room_number);
    } else {
        printf("Invalid room number.\n");
    }
}

void display_menu() {
    printf("\nHotel Management System\n");
    printf("1. Display Rooms\n");
    printf("2. Book Room\n");
    printf("3. Check Out\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Hotel hotel;
    initialize_hotel(&hotel);
    int choice;
    char guest_name[MAX_NAME_LEN];
    int room_number;

    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_rooms(&hotel);
                break;
            case 2:
                printf("Enter guest name: ");
                scanf("%s", guest_name);
                room_number = book_room(&hotel, guest_name);
                if (room_number != -1) {
                    printf("Room %d successfully booked for %s.\n", room_number, guest_name);
                } else {
                    printf("Sorry, no rooms available.\n");
                }
                break;
            case 3:
                printf("Enter room number to check out: ");
                scanf("%d", &room_number);
                check_out(&hotel, room_number);
                break;
            case 4:
                printf("Exiting the system...\n");
                exit(0);
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}