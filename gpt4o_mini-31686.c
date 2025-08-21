//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_BOOKINGS 100

typedef struct {
    int roomNumber;
    int isAvailable;
    char guestName[50];
} Room;

typedef struct {
    int bookingId;
    int roomNumber;
    char guestName[50];
    char checkInDate[11];
    char checkOutDate[11];
} Booking;

Room rooms[MAX_ROOMS];
Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isAvailable = 1;  // All rooms are initially available
        strcpy(rooms[i].guestName, "");
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isAvailable) {
            printf("Room Number: %d\n", rooms[i].roomNumber);
        }
    }
}

void bookRoom() {
    if (bookingCount >= MAX_BOOKINGS) {
        printf("Booking limit reached. Cannot book more rooms.\n");
        return;
    }

    int roomNumber;
    char guestName[50];
    char checkInDate[11], checkOutDate[11];

    displayAvailableRooms();
    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !rooms[roomNumber - 1].isAvailable) {
        printf("Invalid room number or room is not available.\n");
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]s", guestName);
    printf("Enter check-in date (YYYY-MM-DD): ");
    scanf("%s", checkInDate);
    printf("Enter check-out date (YYYY-MM-DD): ");
    scanf("%s", checkOutDate);

    rooms[roomNumber - 1].isAvailable = 0;
    strcpy(rooms[roomNumber - 1].guestName, guestName);

    bookings[bookingCount].bookingId = bookingCount + 1;
    bookings[bookingCount].roomNumber = roomNumber;
    strcpy(bookings[bookingCount].guestName, guestName);
    strcpy(bookings[bookingCount].checkInDate, checkInDate);
    strcpy(bookings[bookingCount].checkOutDate, checkOutDate);
    
    bookingCount++;

    printf("Room %d booked successfully for %s from %s to %s.\n", roomNumber, guestName, checkInDate, checkOutDate);
}

void displayBookings() {
    printf("Current Bookings:\n");
    for (int i = 0; i < bookingCount; i++) {
        printf("Booking ID: %d, Room Number: %d, Guest Name: %s, Check-In: %s, Check-Out: %s\n",
                bookings[i].bookingId,
                bookings[i].roomNumber,
                bookings[i].guestName,
                bookings[i].checkInDate,
                bookings[i].checkOutDate);
    }
}

void checkOut() {
    int bookingId;
    printf("Enter booking ID to check out: ");
    scanf("%d", &bookingId);

    if (bookingId < 1 || bookingId > bookingCount) {
        printf("Invalid booking ID.\n");
        return;
    }

    int roomNumber = bookings[bookingId - 1].roomNumber;
    rooms[roomNumber - 1].isAvailable = 1;
    strcpy(rooms[roomNumber - 1].guestName, "");

    printf("Checked out from room %d successfully.\n", roomNumber);
}

int main() {
    initializeRooms();
    int choice;

    while (1) {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Available Rooms\n");
        printf("2. Book a Room\n");
        printf("3. Display Current Bookings\n");
        printf("4. Check Out\n");
        printf("5. Exit\n");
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
                displayBookings();
                break;
            case 4:
                checkOut();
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