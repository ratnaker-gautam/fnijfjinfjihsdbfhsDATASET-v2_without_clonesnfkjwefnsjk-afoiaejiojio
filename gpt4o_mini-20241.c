//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int nights;
    float pricePerNight;
    int isOccupied;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0;
    }
}

void checkIn() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int nights;
    float pricePerNight;

    printf("Enter Room Number (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--;  // Adjust to zero-based index

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (rooms[roomNumber].isOccupied) {
        printf("Room %d is already occupied!\n", roomNumber + 1);
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guestName);
    printf("Enter Number of Nights: ");
    scanf("%d", &nights);
    printf("Enter Price per Night: ");
    scanf("%f", &pricePerNight);

    strcpy(rooms[roomNumber].guestName, guestName);
    rooms[roomNumber].nights = nights;
    rooms[roomNumber].pricePerNight = pricePerNight;
    rooms[roomNumber].isOccupied = 1;

    printf("Checked in %s to Room %d for %d nights.\n", guestName, roomNumber + 1, nights);
}

void checkOut() {
    int roomNumber;

    printf("Enter Room Number (1 to %d) for checkout: ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    roomNumber--;  // Adjust to zero-based index

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!rooms[roomNumber].isOccupied) {
        printf("Room %d is not occupied!\n", roomNumber + 1);
        return;
    }

    printf("Checked out %s from Room %d.\n", rooms[roomNumber].guestName, roomNumber + 1);
    rooms[roomNumber].isOccupied = 0;
    memset(rooms[roomNumber].guestName, 0, MAX_NAME_LENGTH);
}

void viewRoomStatus() {
    printf("Room Number\tGuest Name\tNights\tPrice/Night\tStatus\n");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isOccupied) {
            printf("%d\t\t%s\t\t%d\t%.2f\t\tOccupied\n", 
                rooms[i].roomNumber, rooms[i].guestName, rooms[i].nights, rooms[i].pricePerNight);
        } else {
            printf("%d\t\tNot Occupied\n", rooms[i].roomNumber);
        }
    }
}

void menu() {
    int choice;
    do {
        printf("\n===== Hotel Management System =====\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. View Room Status\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                checkIn();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                viewRoomStatus();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);
}

int main() {
    initializeRooms();
    menu();
    return 0;
}