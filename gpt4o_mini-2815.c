//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: surprised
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

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0;
        strcpy(rooms[i].guestName, "");
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!rooms[i].isOccupied) {
            printf("Room %d is available.\n", rooms[i].roomNumber);
        }
    }
}

void checkInGuest() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];

    printf("Enter room number to check in: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not available for check-in.\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    scanf("%s", guestName);

    rooms[roomNumber - 1].isOccupied = 1;
    strcpy(rooms[roomNumber - 1].guestName, guestName);
    printf("Guest %s has been checked into room %d.\n", guestName, roomNumber);
}

void checkOutGuest() {
    int roomNumber;

    printf("Enter room number to check out: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not currently occupied.\n", roomNumber);
        return;
    }

    printf("Guest %s has checked out from room %d.\n",
           rooms[roomNumber - 1].guestName, roomNumber);
    rooms[roomNumber - 1].isOccupied = 0;
    strcpy(rooms[roomNumber - 1].guestName, "");
}

void displayOccupiedRooms() {
    printf("Occupied Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isOccupied) {
            printf("Room %d is occupied by %s.\n",
                   rooms[i].roomNumber, rooms[i].guestName);
        }
    }
}

void displayMenu() {
    printf("\n--- Hotel Management System ---\n");
    printf("1. Check In\n");
    printf("2. Check Out\n");
    printf("3. Display Available Rooms\n");
    printf("4. Display Occupied Rooms\n");
    printf("5. Exit\n");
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
                checkInGuest();
                break;
            case 2:
                checkOutGuest();
                break;
            case 3:
                displayAvailableRooms();
                break;
            case 4:
                displayOccupiedRooms();
                break;
            case 5:
                printf("Exiting... Thank you for using the Hotel Management System!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}