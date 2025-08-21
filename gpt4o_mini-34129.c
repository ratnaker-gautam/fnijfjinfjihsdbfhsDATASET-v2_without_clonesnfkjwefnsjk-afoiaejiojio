//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef enum {
    SINGLE = 1,
    DOUBLE,
    SUITE
} RoomType;

typedef struct {
    int roomNumber;
    RoomType roomType;
    char guestName[MAX_NAME_LEN];
    int isBooked; 
} Room;

Room hotel[MAX_ROOMS];

void initializeHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1; 
        hotel[i].isBooked = 0; 
    }
}

void displayRoomDetails() {
    printf("\nRoom Number | Room Type | Status\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked) {
            printf("%12d | %9s | Occupied by %s\n", hotel[i].roomNumber,
                   hotel[i].roomType == SINGLE ? "Single" :
                   hotel[i].roomType == DOUBLE ? "Double" : "Suite",
                   hotel[i].guestName);
        } else {
            printf("%12d | %9s | Available\n", hotel[i].roomNumber,
                   hotel[i].roomType == SINGLE ? "Single" :
                   hotel[i].roomType == DOUBLE ? "Double" : "Suite");
        }
    }
}

void bookRoom() {
    int roomNumber, type;
    char guestName[MAX_NAME_LEN];

    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotel[roomNumber - 1].isBooked) {
        printf("Invalid room number or already booked.\n");
        return;
    }

    printf("Select Room Type (1: Single, 2: Double, 3: Suite): ");
    scanf("%d", &type);

    if (type < 1 || type > 3) {
        printf("Invalid room type selected.\n");
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guestName);

    hotel[roomNumber - 1].roomType = (RoomType)type;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    hotel[roomNumber - 1].isBooked = 1;

    printf("Room %d booked successfully for %s.\n", roomNumber, guestName);
}

void checkoutRoom() {
    int roomNumber;

    printf("Enter Room Number to Checkout (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotel[roomNumber - 1].isBooked) {
        printf("Invalid room number or room is already vacant.\n");
        return;
    }

    hotel[roomNumber - 1].isBooked = 0;
    printf("Room %d checked out successfully.\n", roomNumber);
}

void displayMenu() {
    printf("\n----- Hotel Management System -----\n");
    printf("1. Display Room Details\n");
    printf("2. Book a Room\n");
    printf("3. Checkout a Room\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

int main() {
    int choice;

    initializeHotel();

    do {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayRoomDetails();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkoutRoom();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}