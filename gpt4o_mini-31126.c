//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LEN 50

typedef struct {
    int roomNumber;
    int isAvailable;
    char guestName[NAME_LEN];
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isAvailable = 1; // All rooms are initially available
        strcpy(hotel[i].guestName, "");
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isAvailable) {
            printf("Room %d\n", hotel[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[NAME_LEN];

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (!hotel[roomNumber - 1].isAvailable) {
        printf("Room %d is not available.\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    scanf("%s", guestName);
    
    hotel[roomNumber - 1].isAvailable = 0; // Mark room as booked
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    printf("Room %d has been successfully booked for %s.\n", roomNumber, guestName);
}

void checkoutRoom() {
    int roomNumber;

    printf("Enter room number to checkout: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (hotel[roomNumber - 1].isAvailable) {
        printf("Room %d is already available. Cannot checkout.\n", roomNumber);
        return;
    }

    hotel[roomNumber - 1].isAvailable = 1; // Mark room as available
    strcpy(hotel[roomNumber - 1].guestName, ""); // Clear guest name
    printf("Room %d has been successfully checked out.\n", roomNumber);
}

void displayRoomInfo() {
    printf("Room Information:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isAvailable) {
            printf("Room %d: Available\n", hotel[i].roomNumber);
        } else {
            printf("Room %d: Booked by %s\n", hotel[i].roomNumber, hotel[i].guestName);
        }
    }
}

int main() {
    int choice;

    initializeRooms();

    do {
        printf("\nHotel Management System Menu:\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book Room\n");
        printf("3. Check-out Room\n");
        printf("4. Display Room Information\n");
        printf("5. Exit\n");
        printf("Choose an option (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkoutRoom();
                break;
            case 4:
                displayRoomInfo();
                break;
            case 5:
                printf("Exiting the system.\n");
                break;
            default:
                printf("Invalid choice. Please select from (1-5).\n");
        }
    } while (choice != 5);

    return 0;
}