//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100

typedef struct {
    int roomNumber;
    char guestName[50];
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
        hotel->rooms[i].isOccupied = 0; // Initially all rooms are available
        strcpy(hotel->rooms[i].guestName, "");
    }
}

void displayRooms(const Hotel *hotel) {
    printf("\nRoom Status:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (hotel->rooms[i].isOccupied) {
            printf("Room %d: Occupied by %s\n", hotel->rooms[i].roomNumber, hotel->rooms[i].guestName);
        } else {
            printf("Room %d: Available\n", hotel->rooms[i].roomNumber);
        }
    }
}

void checkIn(Hotel *hotel) {
    int roomNumber;
    char guestName[50];

    printf("Enter Room Number (1-%d): ", hotel->totalRooms);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for 0-based index

    if (roomNumber < 0 || roomNumber >= hotel->totalRooms) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel->rooms[roomNumber].isOccupied) {
        printf("Room %d is already occupied.\n", hotel->rooms[roomNumber].roomNumber);
    } else {
        printf("Enter Guest Name: ");
        scanf(" %[^\n]", guestName);
        hotel->rooms[roomNumber].isOccupied = 1;
        strcpy(hotel->rooms[roomNumber].guestName, guestName);
        printf("Check-in successful for %s in room %d.\n", guestName, hotel->rooms[roomNumber].roomNumber);
    }
}

void checkOut(Hotel *hotel) {
    int roomNumber;

    printf("Enter Room Number for check-out (1-%d): ", hotel->totalRooms);
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for 0-based index

    if (roomNumber < 0 || roomNumber >= hotel->totalRooms) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel->rooms[roomNumber].isOccupied) {
        printf("Room %d is already available.\n", hotel->rooms[roomNumber].roomNumber);
    } else {
        printf("Check-out successful for %s from room %d.\n", hotel->rooms[roomNumber].guestName, hotel->rooms[roomNumber].roomNumber);
        hotel->rooms[roomNumber].isOccupied = 0;
        strcpy(hotel->rooms[roomNumber].guestName, "");
    }
}

void displayMenu() {
    printf("\nWelcome to the Hotel Management System\n");
    printf("1. Display Room Status\n");
    printf("2. Check In\n");
    printf("3. Check Out\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Hotel hotel;
    initializeHotel(&hotel, MAX_ROOMS);

    int choice;
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayRooms(&hotel);
                break;
            case 2:
                checkIn(&hotel);
                break;
            case 3:
                checkOut(&hotel);
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}