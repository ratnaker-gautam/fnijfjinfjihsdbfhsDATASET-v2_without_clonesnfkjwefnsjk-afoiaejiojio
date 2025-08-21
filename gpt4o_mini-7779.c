//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_NAME_LENGTH 50
#define MAX_ROOMS 20

typedef struct {
    int room_number;
    int is_available;
    char guest_name[MAX_NAME_LENGTH];
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].is_available = 1; // All rooms available initially
        strcpy(rooms[i].guest_name, "");
    }
}

void display_rooms() {
    printf("\nRoom List:\n");
    printf("Room Number\tAvailability\tGuest Name\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", rooms[i].room_number,
               rooms[i].is_available ? "Available" : "Booked",
               rooms[i].is_available ? "N/A" : rooms[i].guest_name);
    }
}

int book_room(const char *name) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].is_available) {
            rooms[i].is_available = 0;
            strcpy(rooms[i].guest_name, name);
            printf("Room %d booked successfully for %s.\n", rooms[i].room_number, name);
            return rooms[i].room_number;
        }
    }
    printf("No rooms available.\n");
    return -1;
}

void check_out(int room_number) {
    if (room_number > 0 && room_number <= MAX_ROOMS && !rooms[room_number - 1].is_available) {
        rooms[room_number - 1].is_available = 1;
        strcpy(rooms[room_number - 1].guest_name, "");
        printf("Checked out successfully from room %d.\n", room_number);
    } else {
        printf("Invalid room number or room already available.\n");
    }
}

void display_guest_info(int room_number) {
    if (room_number > 0 && room_number <= MAX_ROOMS) {
        if (!rooms[room_number - 1].is_available) {
            printf("Guest Name in Room %d: %s\n", room_number, rooms[room_number - 1].guest_name);
        } else {
            printf("Room %d is available.\n", room_number);
        }
    } else {
        printf("Invalid room number.\n");
    }
}

int main() {
    int choice;
    char name[MAX_NAME_LENGTH];
    int room_number;

    initialize_rooms();

    do {
        printf("\nHotel Management System\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Check Out\n");
        printf("4. Display Guest Info\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            // Clear stdin buffer
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                display_rooms();
                break;
            case 2:
                printf("Enter guest name: ");
                scanf(" %[^\n]%*c", name); // Read string with spaces
                book_room(name);
                break;
            case 3:
                printf("Enter room number to check out: ");
                scanf("%d", &room_number);
                check_out(room_number);
                break;
            case 4:
                printf("Enter room number to get guest info: ");
                scanf("%d", &room_number);
                display_guest_info(room_number);
                break;
            case 5:
                printf("Exiting the system.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}