//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Claude Shannon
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
        hotelRooms[i].isOccupied = 0;
        strcpy(hotelRooms[i].guestName, "");
    }
}

void checkIn(int roomNumber, const char* guestName) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }
    if (hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied!\n", roomNumber);
        return;
    }
    hotelRooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
    printf("Checked in %s to room %d.\n", guestName, roomNumber);
}

void checkOut(int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }
    if (!hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not occupied!\n", roomNumber);
        return;
    }
    printf("Checked out %s from room %d.\n", hotelRooms[roomNumber - 1].guestName, roomNumber);
    hotelRooms[roomNumber - 1].isOccupied = 0;
    strcpy(hotelRooms[roomNumber - 1].guestName, "");
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotelRooms[i].isOccupied) {
            printf("Room %d\n", hotelRooms[i].roomNumber);
        }
    }
}

void displayOccupants() {
    printf("Occupied Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isOccupied) {
            printf("Room %d: %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        }
    }
}

int main() {
    initializeRooms();
    
    int choice, roomNumber;
    char guestName[NAME_LENGTH];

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
            case 1:
                printf("Enter Room Number (1-%d): ", MAX_ROOMS);
                scanf("%d", &roomNumber);
                printf("Enter Guest Name: ");
                scanf(" %[^\n]", guestName);
                checkIn(roomNumber, guestName);
                break;
            case 2:
                printf("Enter Room Number to Check Out (1-%d): ", MAX_ROOMS);
                scanf("%d", &roomNumber);
                checkOut(roomNumber);
                break;
            case 3:
                displayAvailableRooms();
                break;
            case 4:
                displayOccupants();
                break;
            case 5:
                printf("Exiting... Thank you!\n");
                return 0;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    }
    
    return 0;
}