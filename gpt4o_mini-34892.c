//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: intelligent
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

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0; // 0 means the room is available
        strcpy(hotelRooms[i].guestName, "");
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[NAME_LENGTH];

    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already booked by %s.\n", roomNumber, hotelRooms[roomNumber - 1].guestName);
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]%*c", guestName); // Read string with spaces

    hotelRooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
    printf("Room %d booked successfully for %s!\n", roomNumber, guestName);
}

void checkoutRoom() {
    int roomNumber;

    printf("Enter Room Number to Checkout (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not currently occupied.\n", roomNumber);
        return;
    }

    printf("Checking out %s from Room %d.\n", hotelRooms[roomNumber - 1].guestName, roomNumber);
    hotelRooms[roomNumber - 1].isOccupied = 0;
    strcpy(hotelRooms[roomNumber - 1].guestName, "");
}

void viewRoomStatus() {
    printf("Room Status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isOccupied) {
            printf("Room %d: Occupied by %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        } else {
            printf("Room %d: Available\n", hotelRooms[i].roomNumber);
        }
    }
}

void displayMenu() {
    printf("Hotel Management System\n");
    printf("1. Book Room\n");
    printf("2. Checkout Room\n");
    printf("3. View Room Status\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

int main() {
    int choice;

    initializeRooms();

    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookRoom();
                break;
            case 2:
                checkoutRoom();
                break;
            case 3:
                viewRoomStatus();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
        printf("\n");
    }

    return 0;
}