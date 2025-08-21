//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_BOOKINGS 100

typedef struct {
    int roomNumber;
    char type[30];
    float price;
    int isBooked;
} Room;

typedef struct {
    int bookingID;
    char guestName[50];
    int roomNumber;
    char checkIn[11];
    char checkOut[11];
} Booking;

Room rooms[MAX_ROOMS];
Booking bookings[MAX_BOOKINGS];
int roomCount = 0;
int bookingCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        if (i % 2 == 0) {
            strcpy(rooms[i].type, "Single");
            rooms[i].price = 100.0;
        } else {
            strcpy(rooms[i].type, "Double");
            rooms[i].price = 150.0;
        }
        rooms[i].isBooked = 0;
    }
    roomCount = MAX_ROOMS;
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    printf("Room Number | Type   | Daily Price | Status\n");
    printf("-------------------------------------------\n");
    for (int i = 0; i < roomCount; i++) {
        if (!rooms[i].isBooked) {
            printf("%-12d | %-6s | $%-12.2f | Available\n",
                   rooms[i].roomNumber, rooms[i].type, rooms[i].price);
        }
    }
}

void bookRoom() {
    if (bookingCount >= MAX_BOOKINGS) {
        printf("Booking limit reached!\n");
        return;
    }

    int roomNumber;
    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    roomNumber -= 1; // Adjust for 0-based index

    if (roomNumber >= 0 && roomNumber < roomCount && !rooms[roomNumber].isBooked) {
        bookings[bookingCount].bookingID = bookingCount + 1;
        printf("Enter guest name: ");
        scanf("%s", bookings[bookingCount].guestName);
        bookings[bookingCount].roomNumber = rooms[roomNumber].roomNumber;
        printf("Enter check-in date (YYYY-MM-DD): ");
        scanf("%s", bookings[bookingCount].checkIn);
        printf("Enter check-out date (YYYY-MM-DD): ");
        scanf("%s", bookings[bookingCount].checkOut);

        rooms[roomNumber].isBooked = 1;
        bookingCount++;
        printf("Room %d booked successfully!\n", rooms[roomNumber].roomNumber);
    } else {
        printf("Invalid room number or room already booked!\n");
    }
}

void cancelBooking() {
    int bookingID;
    printf("Enter booking ID to cancel: ");
    scanf("%d", &bookingID);

    if (bookingID > 0 && bookingID <= bookingCount) {
        int roomNumber = bookings[bookingID - 1].roomNumber - 1;
        rooms[roomNumber].isBooked = 0;
        printf("Booking ID %d canceled successfully!\n", bookingID);
    } else {
        printf("Invalid booking ID!\n");
    }
}

void viewBookings() {
    printf("\nCurrent Bookings:\n");
    printf("Booking ID | Guest Name | Room Number | Check-in Date | Check-out Date\n");
    printf("------------------------------------------------------------------------\n");
    for (int i = 0; i < bookingCount; i++) {
        printf("%-11d | %-10s | %-11d | %-13s | %s\n",
               bookings[i].bookingID, bookings[i].guestName,
               bookings[i].roomNumber, bookings[i].checkIn,
               bookings[i].checkOut);
    }
}

int main() {
    initializeRooms();
    int choice;

    do {
        printf("\nC Hotel Management System\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Cancel Booking\n");
        printf("4. View Bookings\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                cancelBooking();
                break;
            case 4:
                viewBookings();
                break;
            case 5:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}