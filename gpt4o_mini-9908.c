//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int roomNumber;
    char customerName[MAX_NAME_LEN];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];
int totalRooms = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
        strcpy(hotel[i].customerName, "");
    }
    totalRooms = MAX_ROOMS;
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < totalRooms; i++) {
        if (!hotel[i].isOccupied) {
            printf("Room %d\n", hotel[i].roomNumber);
        }
    }
}

void checkIn() {
    char name[MAX_NAME_LEN];
    int roomNumber;

    displayAvailableRooms();
    printf("Enter room number to check in: ");
    scanf("%d", &roomNumber);
    roomNumber -= 1; // Adjusting to zero-based index

    if (roomNumber < 0 || roomNumber >= totalRooms || hotel[roomNumber].isOccupied) {
        printf("Invalid room number or room is already occupied.\n");
        return;
    }

    printf("Enter your name: ");
    scanf(" %[^\n]s", name); // Read string with spaces

    hotel[roomNumber].isOccupied = 1;
    strcpy(hotel[roomNumber].customerName, name);
    printf("Checked in successfully to room %d\n", hotel[roomNumber].roomNumber);
}

void checkOut() {
    int roomNumber;

    printf("Enter room number to check out: ");
    scanf("%d", &roomNumber);
    roomNumber -= 1; // Adjusting to zero-based index

    if (roomNumber < 0 || roomNumber >= totalRooms || !hotel[roomNumber].isOccupied) {
        printf("Invalid room number or room is not occupied.\n");
        return;
    }

    hotel[roomNumber].isOccupied = 0;
    strcpy(hotel[roomNumber].customerName, "");
    printf("Checked out successfully from room %d\n", hotel[roomNumber].roomNumber);
}

void displayOccupants() {
    printf("Current Room Occupants:\n");
    for (int i = 0; i < totalRooms; i++) {
        if (hotel[i].isOccupied) {
            printf("Room %d: %s\n", hotel[i].roomNumber, hotel[i].customerName);
        }
    }
}

void hotelMenu() {
    int choice;
    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. Display Available Rooms\n");
        printf("4. Display Occupants\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: checkIn(); break;
            case 2: checkOut(); break;
            case 3: displayAvailableRooms(); break;
            case 4: displayOccupants(); break;
            case 5: exit(0);
            default: printf("Invalid option. Please choose again.\n");
        }
    }
}

int main() {
    initializeRooms();
    hotelMenu();
    return 0;
}