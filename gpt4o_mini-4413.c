//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    int isOccupied;
    char customerName[NAME_LENGTH];
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0; // All rooms are initially empty
        strcpy(hotelRooms[i].customerName, "");
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotelRooms[i].isOccupied) {
            printf("Room Number: %d\n", hotelRooms[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char customerName[NAME_LENGTH];

    printf("Enter room number to book (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    getchar(); // To consume newline
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied.\n", roomNumber);
        return;
    }

    printf("Enter customer name: ");
    fgets(customerName, NAME_LENGTH, stdin);
    customerName[strcspn(customerName, "\n")] = 0; // Remove newline character

    hotelRooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotelRooms[roomNumber - 1].customerName, customerName);
    printf("Room %d booked for %s.\n", roomNumber, customerName);
}

void displayCurrentBookings() {
    printf("Current Bookings:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isOccupied) {
            printf("Room Number: %d, Customer Name: %s\n",
                   hotelRooms[i].roomNumber, hotelRooms[i].customerName);
        }
    }
}

int main() {
    int choice;
    initializeRooms();

    while (1) {
        printf("\n=== Hotel Management System ===\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book Room\n");
        printf("3. Display Current Bookings\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                displayCurrentBookings();
                break;
            case 4:
                printf("Exiting the system. Have a nice day!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}