//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 100

typedef struct {
    int roomNumber;
    int isBooked; // 1 if booked, 0 if available
    char guestName[MAX_NAME_LENGTH];
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isBooked = 0;
        strcpy(hotelRooms[i].guestName, "N/A");
    }
}

int bookRoom(char *guestName) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isBooked == 0) {
            hotelRooms[i].isBooked = 1; // Mark room as booked
            strcpy(hotelRooms[i].guestName, guestName);
            printf("Room %d booked successfully for %s.\n", hotelRooms[i].roomNumber, guestName);
            return hotelRooms[i].roomNumber;
        }
    }
    printf("No available rooms.\n");
    return -1;
}

void checkOutRoom(int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    if (hotelRooms[roomNumber - 1].isBooked == 0) {
        printf("Room %d is already available.\n", roomNumber);
    } else {
        hotelRooms[roomNumber - 1].isBooked = 0; // Mark room as available
        printf("Room %d checked out successfully.\n", roomNumber);
        strcpy(hotelRooms[roomNumber - 1].guestName, "N/A");
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isBooked == 0) {
            printf("Room %d\n", hotelRooms[i].roomNumber);
        }
    }
}

void displayOccupiedRooms() {
    printf("Occupied Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isBooked == 1) {
            printf("Room %d booked by: %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        }
    }
}

int main() {
    initializeRooms();
    int choice;
    char guestName[MAX_NAME_LENGTH];
    int roomNumber;

    do {
        printf("\nHotel Management System\n");
        printf("1. Book Room\n");
        printf("2. Check Out Room\n");
        printf("3. Display Available Rooms\n");
        printf("4. Display Occupied Rooms\n");
        printf("5. Exit\n");
        printf("Choose an option (1-5): ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter guest name: ");
                scanf("%s", guestName);
                bookRoom(guestName);
                break;
            case 2:
                printf("Enter room number to check out: ");
                scanf("%d", &roomNumber);
                checkOutRoom(roomNumber);
                break;
            case 3:
                displayAvailableRooms();
                break;
            case 4:
                displayOccupiedRooms();
                break;
            case 5:
                printf("Exiting the system.\n");
                break;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (choice != 5);

    return 0;
}