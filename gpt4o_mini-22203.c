//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int isOccupied;
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0; // Initialize all rooms as unoccupied
        strcpy(hotelRooms[i].guestName, "");
    }
}

void checkIn(int roomNumber, const char* guestName) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    if (hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied.\n", roomNumber);
    } else {
        hotelRooms[roomNumber - 1].isOccupied = 1;
        strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
        printf("Checked in %s to room %d.\n", guestName, roomNumber);
    }
}

void checkOut(int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    if (!hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already vacant.\n", roomNumber);
    } else {
        hotelRooms[roomNumber - 1].isOccupied = 0;
        printf("Checked out from room %d.\n", roomNumber);
        strcpy(hotelRooms[roomNumber - 1].guestName, "");
    }
}

void viewRooms() {
    printf("Room Number\tGuest Name\tStatus\n");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", hotelRooms[i].roomNumber,
               hotelRooms[i].isOccupied ? hotelRooms[i].guestName : "Vacant",
               hotelRooms[i].isOccupied ? "Occupied" : "Vacant");
    }
}

void menu() {
    printf("=== Hotel Management System ===\n");
    printf("1. Check In\n");
    printf("2. Check Out\n");
    printf("3. View Rooms\n");
    printf("4. Exit\n");
}

int main() {
    initializeRooms();
    int choice;
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];

    while (1) {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room number (1-%d): ", MAX_ROOMS);
                scanf("%d", &roomNumber);
                printf("Enter guest name: ");
                getchar(); // To consume newline character
                fgets(guestName, MAX_NAME_LENGTH, stdin);
                guestName[strcspn(guestName, "\n")] = 0; // Remove trailing newline
                checkIn(roomNumber, guestName);
                break;
            case 2:
                printf("Enter room number to check out (1-%d): ", MAX_ROOMS);
                scanf("%d", &roomNumber);
                checkOut(roomNumber);
                break;
            case 3:
                viewRooms();
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
        printf("\n");
    }

    return 0;
}