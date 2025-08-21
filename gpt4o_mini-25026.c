//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
        strcpy(hotel[i].guestName, "");
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isOccupied) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
}

void checkIn() {
    int roomNumber;
    char guestName[MAX_NAME];

    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for array indexing

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[roomNumber].isOccupied) {
        printf("Room is already occupied!\n");
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guestName); // Read string with spaces
    hotel[roomNumber].isOccupied = 1;
    strcpy(hotel[roomNumber].guestName, guestName);
    printf("Check-in successful! Welcome %s!\n", guestName);
}

void checkOut() {
    int roomNumber;

    printf("Enter Room Number to check out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for array indexing

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel[roomNumber].isOccupied) {
        printf("Room is not occupied!\n");
        return;
    }

    printf("Goodbye %s! Room Number %d is now available.\n", hotel[roomNumber].guestName, hotel[roomNumber].roomNumber);
    hotel[roomNumber].isOccupied = 0;
    strcpy(hotel[roomNumber].guestName, "");
}

void displayHotelStatus() {
    printf("\nHotel Status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            printf("Room %d: Occupied by %s\n", hotel[i].roomNumber, hotel[i].guestName);
        } else {
            printf("Room %d: Available\n", hotel[i].roomNumber);
        }
    }
}

int main() {
    int choice;

    initializeHotel();

    do {
        printf("\n--- Hotel Management System ---\n");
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
                printf("Exiting the system. Have a nice day!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}