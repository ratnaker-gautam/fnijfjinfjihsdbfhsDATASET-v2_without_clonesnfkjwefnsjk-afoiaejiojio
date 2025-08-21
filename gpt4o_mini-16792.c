//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0; // Not occupied initially
        strcpy(hotel[i].guestName, ""); // Initialize guest name to empty
    }
}

void displayRooms() {
    printf("\nRoom Status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            printf("Room %d: Occupied by %s\n", hotel[i].roomNumber, hotel[i].guestName);
        } else {
            printf("Room %d: Available\n", hotel[i].roomNumber);
        }
    }
}

void checkIn() {
    int roomNumber;
    char guestName[NAME_LENGTH];

    printf("Enter room number to check in (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // to align with array index

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (hotel[roomNumber].isOccupied) {
        printf("Room %d is already occupied.\n", hotel[roomNumber].roomNumber);
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guestName); // Read string with spaces

    hotel[roomNumber].isOccupied = 1;
    strcpy(hotel[roomNumber].guestName, guestName);

    printf("Checked in %s to room %d.\n", guestName, hotel[roomNumber].roomNumber);
}

void checkOut() {
    int roomNumber;

    printf("Enter room number to check out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // to align with array index

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (!hotel[roomNumber].isOccupied) {
        printf("Room %d is not occupied.\n", hotel[roomNumber].roomNumber);
        return;
    }

    printf("Checked out %s from room %d.\n", hotel[roomNumber].guestName, hotel[roomNumber].roomNumber);
    hotel[roomNumber].isOccupied = 0; // Mark room as available
    strcpy(hotel[roomNumber].guestName, ""); // Clear guest name
}

void hotelMenu() {
    int choice;

    do {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Rooms\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please choose again.\n");
        }
    } while (choice != 4);
}

int main() {
    initializeHotel();
    hotelMenu();
    return 0;
}