//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int isOccupied; // 0 for vacant, 1 for occupied
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0; // All rooms start as vacant
        strcpy(hotelRooms[i].guestName, ""); // No guest by default
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotelRooms[i].isOccupied) {
            printf("Room Number: %d\n", hotelRooms[i].roomNumber);
        }
    }
}

void checkInRoom() {
    int roomNum;
    char guest[MAX_NAME_LENGTH];
    
    displayAvailableRooms();
    printf("Enter room number to check in: ");
    scanf("%d", &roomNum);
    getchar(); // To consume the newline character
    printf("Enter guest name: ");
    fgets(guest, sizeof(guest), stdin);
    guest[strcspn(guest, "\n")] = 0; // Remove newline character
    
    if (roomNum < 1 || roomNum > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (hotelRooms[roomNum - 1].isOccupied) {
        printf("Room %d is already occupied.\n", roomNum);
    } else {
        hotelRooms[roomNum - 1].isOccupied = 1;
        strcpy(hotelRooms[roomNum - 1].guestName, guest);
        printf("Checked in %s to room %d.\n", guest, roomNum);
    }
}

void checkOutRoom() {
    int roomNum;

    printf("Enter room number to check out: ");
    scanf("%d", &roomNum);

    if (roomNum < 1 || roomNum > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (!hotelRooms[roomNum - 1].isOccupied) {
        printf("Room %d is already vacant.\n", roomNum);
    } else {
        printf("Checked out %s from room %d.\n", hotelRooms[roomNum - 1].guestName, roomNum);
        hotelRooms[roomNum - 1].isOccupied = 0;
        strcpy(hotelRooms[roomNum - 1].guestName, ""); // Reset guest name
    }
}

void displayOccupiedRooms() {
    printf("\nOccupied Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isOccupied) {
            printf("Room Number: %d, Guest: %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        }
    }
}

void hotelMenu() {
    int choice;

    do {
        printf("\n=== Welcome to the Hotel Management System ===\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. View Available Rooms\n");
        printf("4. View Occupied Rooms\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                checkInRoom();
                break;
            case 2:
                checkOutRoom();
                break;
            case 3:
                displayAvailableRooms();
                break;
            case 4:
                displayOccupiedRooms();
                break;
            case 5:
                printf("Exiting the Hotel Management System. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 5);
}

int main() {
    initializeRooms();
    hotelMenu();
    return 0;
}