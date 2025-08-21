//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LEN 100

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int isOccupied;
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; ++i) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0;  // 0 means not occupied
        strcpy(hotelRooms[i].guestName, "");
    }
}

void displayRooms() {
    printf("Room Number\tGuest Name\tStatus\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; ++i) {
        printf("%-12d\t%-12s\t%s\n", 
               hotelRooms[i].roomNumber, 
               hotelRooms[i].isOccupied ? hotelRooms[i].guestName : "Available",
               hotelRooms[i].isOccupied ? "Occupied" : "Available");
    }
}

void checkIn(int roomNumber, const char* guestName) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }
    if (hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied!\n", roomNumber);
    } else {
        hotelRooms[roomNumber - 1].isOccupied = 1;
        strncpy(hotelRooms[roomNumber - 1].guestName, guestName, MAX_NAME_LEN);
        printf("Check-in successful for %s in room %d.\n", guestName, roomNumber);
    }
}

void checkOut(int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }
    if (!hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not occupied!\n", roomNumber);
    } else {
        hotelRooms[roomNumber - 1].isOccupied = 0;
        strcpy(hotelRooms[roomNumber - 1].guestName, "");
        printf("Check-out successful for room %d.\n", roomNumber);
    }
}

void displayMenu() {
    printf("\n***** Hotel Management System *****\n");
    printf("1. Display all rooms\n");
    printf("2. Check-in\n");
    printf("3. Check-out\n");
    printf("4. Exit\n");
    printf("***********************************\n");
    printf("Choose an option: ");
}

int main() {
    int choice, roomNumber;
    char guestName[MAX_NAME_LEN];

    initializeRooms();

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                printf("Enter room number to check-in: ");
                scanf("%d", &roomNumber);
                printf("Enter guest name: ");
                scanf(" %[^\n]", guestName);  // Read string with spaces
                checkIn(roomNumber, guestName);
                break;
            case 3:
                printf("Enter room number to check-out: ");
                scanf("%d", &roomNumber);
                checkOut(roomNumber);
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}