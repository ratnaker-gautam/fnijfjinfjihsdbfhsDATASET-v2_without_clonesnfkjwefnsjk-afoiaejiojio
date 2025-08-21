//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int nights;
    double pricePerNight;
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0; // Initially, no room is occupied
        hotel[i].pricePerNight = 100.0; // Base price per night
    }
}

void displayRooms() {
    printf("\nRoom Number\tGuest Name\tNights\tPrice\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            printf("%d\t\t%s\t\t%d\t%.2f\n", hotel[i].roomNumber, hotel[i].guestName, hotel[i].nights, hotel[i].pricePerNight * hotel[i].nights);
        } else {
            printf("%d\t\tAvailable\n", hotel[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int nights;

    printf("Enter Room Number to Book (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for array index

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS || hotel[roomNumber].isOccupied) {
        printf("Error: Invalid room number or room already occupied.\n");
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guestName);

    printf("Enter Number of Nights: ");
    scanf("%d", &nights);

    hotel[roomNumber].isOccupied = 1;
    strcpy(hotel[roomNumber].guestName, guestName);
    hotel[roomNumber].nights = nights;

    printf("Room %d has been successfully booked for %s.\n", roomNumber + 1, guestName);
}

void checkoutRoom() {
    int roomNumber;

    printf("Enter Room Number to Checkout (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for array index

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS || !hotel[roomNumber].isOccupied) {
        printf("Error: Invalid room number or room not occupied.\n");
        return;
    }

    printf("Room %d checked out successfully. Thank you, %s! Total Price: %.2f\n", 
            roomNumber + 1, hotel[roomNumber].guestName, hotel[roomNumber].pricePerNight * hotel[roomNumber].nights);

    hotel[roomNumber].isOccupied = 0; // Free the room
    hotel[roomNumber].guestName[0] = '\0'; // Clear guest name
    hotel[roomNumber].nights = 0; // Reset nights
}

void displayMenu() {
    printf("\n===== Welcome to the C Hotel Management System =====\n");
    printf("1. Display Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Checkout a Room\n");
    printf("4. Exit\n");
    printf("===================================================\n");
}

int main() {
    int choice;

    initializeRooms();

    while (1) {
        displayMenu();
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkoutRoom();
                break;
            case 4:
                printf("Exiting the Hotel Management System. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}