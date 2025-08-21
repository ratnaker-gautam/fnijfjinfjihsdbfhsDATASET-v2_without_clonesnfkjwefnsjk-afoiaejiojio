//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int isAvailable; // 1 for available, 0 for booked
} Room;

Room hotel[MAX_ROOMS];

// Function prototypes
void initializeRooms();
void displayRooms();
void bookRoom();
void checkoutRoom();
void viewRoomDetails();

int main() {
    int choice;

    initializeRooms();

    do {
        printf("\n=== Hotel Management System ===\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Checkout a Room\n");
        printf("4. View Room Details\n");
        printf("5. Exit\n");
        printf("==============================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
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
                viewRoomDetails();
                break;
            case 5:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please select from the menu.\n");
        }
    } while (choice != 5);

    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isAvailable = 1; // all rooms are initially available
        strcpy(hotel[i].guestName, ""); // empty guest name
    }
}

void displayRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isAvailable) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[MAX_NAME_LEN];

    printf("Enter Room Number to Book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid Room Number. Please choose a number between 1 and %d.\n", MAX_ROOMS);
        return;
    }

    if (hotel[roomNumber - 1].isAvailable) {
        printf("Enter Guest Name: ");
        scanf(" %[^\n]", guestName); // read string with spaces
        hotel[roomNumber - 1].isAvailable = 0; // mark room as booked
        strcpy(hotel[roomNumber - 1].guestName, guestName);
        printf("Room %d successfully booked for %s.\n", roomNumber, guestName);
    } else {
        printf("Room %d is already booked by %s.\n", roomNumber, hotel[roomNumber - 1].guestName);
    }
}

void checkoutRoom() {
    int roomNumber;

    printf("Enter Room Number to Checkout: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid Room Number. Please choose a number between 1 and %d.\n", MAX_ROOMS);
        return;
    }

    if (!hotel[roomNumber - 1].isAvailable) {
        printf("Guest %s has checked out from Room %d.\n", hotel[roomNumber - 1].guestName, roomNumber);
        hotel[roomNumber - 1].isAvailable = 1; // mark room as available
        strcpy(hotel[roomNumber - 1].guestName, ""); // clear guest's name
    } else {
        printf("Room %d is already available, no guest to checkout.\n", roomNumber);
    }
}

void viewRoomDetails() {
    int roomNumber;

    printf("Enter Room Number to View Details: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid Room Number. Please choose a number between 1 and %d.\n", MAX_ROOMS);
        return;
    }

    if (!hotel[roomNumber - 1].isAvailable) {
        printf("Room Number: %d\n", hotel[roomNumber - 1].roomNumber);
        printf("Guest Name: %s\n", hotel[roomNumber - 1].guestName);
        printf("Availability: Not Available\n");
    } else {
        printf("Room Number: %d\n", hotel[roomNumber - 1].roomNumber);
        printf("Availability: Available\n");
    }
}