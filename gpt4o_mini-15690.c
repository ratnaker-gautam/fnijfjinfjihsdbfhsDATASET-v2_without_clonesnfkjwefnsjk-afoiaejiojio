//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int isOccupied; // 1 for occupied, 0 for available
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int totalRooms;
} Hotel;

void initializeHotel(Hotel *hotel, int totalRooms) {
    hotel->totalRooms = totalRooms;
    for (int i = 0; i < totalRooms; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].isOccupied = 0; // Mark all rooms as available
        strcpy(hotel->rooms[i].guestName, "");
    }
}

void checkIn(Hotel *hotel) {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];

    printf("Enter room number (1-%d): ", hotel->totalRooms);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number.\n");
        return;
    }

    if (hotel->rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied.\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guestName);
    
    hotel->rooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotel->rooms[roomNumber - 1].guestName, guestName);
    printf("Checked in %s to room %d.\n", guestName, roomNumber);
}

void checkOut(Hotel *hotel) {
    int roomNumber;

    printf("Enter room number to check out (1-%d): ", hotel->totalRooms);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number.\n");
        return;
    }

    if (!hotel->rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not occupied.\n", roomNumber);
        return;
    }

    printf("Checked out guest %s from room %d.\n", hotel->rooms[roomNumber - 1].guestName, roomNumber);
    hotel->rooms[roomNumber - 1].isOccupied = 0;
    strcpy(hotel->rooms[roomNumber - 1].guestName, "");
}

void displayRoomStatus(Hotel *hotel) {
    printf("Room Status:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        printf("Room %d: %s\n", hotel->rooms[i].roomNumber, hotel->rooms[i].isOccupied ? hotel->rooms[i].guestName : "Available");
    }
}

void displayMenu() {
    printf("\nHotel Management System\n");
    printf("1. Check In\n");
    printf("2. Check Out\n");
    printf("3. View Room Status\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Hotel hotel;
    int option;

    initializeHotel(&hotel, MAX_ROOMS);

    while (1) {
        displayMenu();
        scanf("%d", &option);

        switch (option) {
            case 1:
                checkIn(&hotel);
                break;
            case 2:
                checkOut(&hotel);
                break;
            case 3:
                displayRoomStatus(&hotel);
                break;
            case 4:
                printf("Exiting system...\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}