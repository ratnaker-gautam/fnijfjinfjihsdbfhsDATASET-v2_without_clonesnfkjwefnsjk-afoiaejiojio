//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char customerName[NAME_LENGTH];
    int isOccupied;
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0;
        strcpy(hotelRooms[i].customerName, "");
    }
}

void checkIn() {
    int roomNumber;
    char customerName[NAME_LENGTH];

    printf("Enter room number (1 - %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied!\n", roomNumber);
        return;
    }

    printf("Enter customer name: ");
    scanf(" %[^\n]s", customerName);
    
    hotelRooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotelRooms[roomNumber - 1].customerName, customerName);
    printf("Room %d has been booked successfully for %s.\n", roomNumber, customerName);
}

void checkOut() {
    int roomNumber;

    printf("Enter room number for checkout (1 - %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not currently occupied.\n", roomNumber);
        return;
    }

    hotelRooms[roomNumber - 1].isOccupied = 0;
    printf("Room %d has been checked out successfully.\n", roomNumber);
}

void displayRooms() {
    printf("Room Number\tCustomer Name\tStatus\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", hotelRooms[i].roomNumber,
               hotelRooms[i].isOccupied ? hotelRooms[i].customerName : "Available",
               hotelRooms[i].isOccupied ? "Occupied" : "Available");
    }
}

void menu() {
    int choice;
    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Check In\n");
        printf("2. Check Out\n");
        printf("3. Display Rooms\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                checkIn();
                break;
            case 2:
                checkOut();
                break;
            case 3:
                displayRooms();
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
}

int main() {
    initializeRooms();
    menu();
    return 0;
}