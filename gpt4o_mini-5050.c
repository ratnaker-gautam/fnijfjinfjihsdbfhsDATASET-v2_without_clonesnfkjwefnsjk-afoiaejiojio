//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 30

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isBooked;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0; // All rooms are initially available
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isBooked) {
            printf("Room %d\n", hotel[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomToBook;
    char guest[NAME_LENGTH];

    printf("Enter Room Number to Book: ");
    scanf("%d", &roomToBook);
    if (roomToBook < 1 || roomToBook > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[roomToBook - 1].isBooked) {
        printf("Room %d is already booked!\n", roomToBook);
    } else {
        printf("Enter Guest Name: ");
        scanf("%s", guest);
        hotel[roomToBook - 1].isBooked = 1;
        strcpy(hotel[roomToBook - 1].guestName, guest);
        printf("Room %d has been booked for %s.\n", roomToBook, guest);
    }
}

void checkOutRoom() {
    int roomToCheckOut;

    printf("Enter Room Number to Check Out: ");
    scanf("%d", &roomToCheckOut);
    if (roomToCheckOut < 1 || roomToCheckOut > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel[roomToCheckOut - 1].isBooked) {
        printf("Room %d is not booked!\n", roomToCheckOut);
    } else {
        printf("Room %d has been checked out from %s.\n", roomToCheckOut, hotel[roomToCheckOut - 1].guestName);
        hotel[roomToCheckOut - 1].isBooked = 0; // Mark room as available
        strcpy(hotel[roomToCheckOut - 1].guestName, "");
    }
}

void viewBookings() {
    printf("Current Bookings:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked) {
            printf("Room %d: %s\n", hotel[i].roomNumber, hotel[i].guestName);
        }
    }
}

void displayMenu() {
    printf("\n***** Hotel Management System *****\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Check Out of a Room\n");
    printf("4. View Current Bookings\n");
    printf("5. Exit\n");
    printf("***********************************\n");
    printf("Enter your choice: ");
}

int main() {
    int choice;
    initializeRooms();
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkOutRoom();
                break;
            case 4:
                viewBookings();
                break;
            case 5:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}