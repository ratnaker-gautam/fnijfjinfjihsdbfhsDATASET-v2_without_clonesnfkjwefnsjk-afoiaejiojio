//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LEN 50

typedef struct {
    int roomNumber;
    int isOccupied;
    char guestName[NAME_LEN];
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0; // All rooms are initially free
        strcpy(hotelRooms[i].guestName, "");
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    int available = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotelRooms[i].isOccupied) {
            printf("Room %d is available.\n", hotelRooms[i].roomNumber);
            available = 1;
        }
    }
    if (!available) {
        printf("No rooms are available at the moment.\n");
    }
}

void checkIn() {
    int roomNumber;
    char guestName[NAME_LEN];
    printf("Enter room number for check-in (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber -= 1; // Adjusting for zero indexing

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS || hotelRooms[roomNumber].isOccupied) {
        printf("Invalid room number or room is already occupied.\n");
        return;
    }

    printf("Enter guest name: ");
    scanf("%s", guestName);

    hotelRooms[roomNumber].isOccupied = 1;
    strcpy(hotelRooms[roomNumber].guestName, guestName);
    printf("Check-in successful for %s in room %d.\n", guestName, hotelRooms[roomNumber].roomNumber);
}

void checkOut() {
    int roomNumber;
    printf("Enter room number for check-out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber -= 1; // Adjusting for zero indexing

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS || !hotelRooms[roomNumber].isOccupied) {
        printf("Invalid room number or room is not occupied.\n");
        return;
    }

    printf("Checking out %s from room %d.\n", hotelRooms[roomNumber].guestName, hotelRooms[roomNumber].roomNumber);
    hotelRooms[roomNumber].isOccupied = 0;
    strcpy(hotelRooms[roomNumber].guestName, "");
    printf("Check-out successful.\n");
}

void displayHotelStatus() {
    printf("\nCurrent Hotel Status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isOccupied) {
            printf("Room %d: Occupied by %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        } else {
            printf("Room %d: Available\n", hotelRooms[i].roomNumber);
        }
    }
}

int main() {
    int choice;

    initializeRooms();

    do {
        printf("\n=== Hotel Management System ===\n");
        printf("1. Display Available Rooms\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. Display Hotel Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                displayHotelStatus();
                break;
            case 5:
                printf("Exiting the system. Thank you for using the Hotel Management System!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}