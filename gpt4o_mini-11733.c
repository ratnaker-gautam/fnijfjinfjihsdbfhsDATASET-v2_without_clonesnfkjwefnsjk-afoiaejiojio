//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: detailed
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

Room hotel[MAX_ROOMS];

void initializeHotel() {
    for(int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
        strcpy(hotel[i].guestName, "");   
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for(int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isOccupied) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
}

void checkInGuest() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];

    displayAvailableRooms();
    
    printf("Enter the room number for check-in: ");
    scanf("%d", &roomNumber);
    roomNumber--; // Adjusting for array index

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS || hotel[roomNumber].isOccupied) {
        printf("Room is either not valid or already occupied.\n");
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]%*c", guestName); // Read a full line including spaces

    hotel[roomNumber].isOccupied = 1;
    strcpy(hotel[roomNumber].guestName, guestName);
    printf("Checked in %s to Room %d successfully.\n", guestName, hotel[roomNumber].roomNumber);
}

void checkOutGuest() {
    int roomNumber;

    printf("Enter the room number for check-out: ");
    scanf("%d", &roomNumber);
    roomNumber--; // Adjusting for array index

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS || !hotel[roomNumber].isOccupied) {
        printf("Room is either not valid or already vacant.\n");
        return;
    }

    printf("Checked out %s from Room %d successfully.\n", hotel[roomNumber].guestName, hotel[roomNumber].roomNumber);
    hotel[roomNumber].isOccupied = 0;
    strcpy(hotel[roomNumber].guestName, "");
}

void displayHotelStatus() {
    printf("Hotel Status:\n");
    for(int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            printf("Room Number: %d | Guest Name: %s\n", hotel[i].roomNumber, hotel[i].guestName);
        }
    }
}

int main() {
    int choice;

    initializeHotel();

    do {
        printf("\n***** Hotel Management System *****\n");
        printf("1. Check In a Guest\n");
        printf("2. Check Out a Guest\n");
        printf("3. Display Available Rooms\n");
        printf("4. Display Hotel Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                checkInGuest();
                break;
            case 2:
                checkOutGuest();
                break;
            case 3:
                displayAvailableRooms();
                break;
            case 4:
                displayHotelStatus();
                break;
            case 5:
                printf("Exiting system. Have a great day!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 5);

    return 0;
}