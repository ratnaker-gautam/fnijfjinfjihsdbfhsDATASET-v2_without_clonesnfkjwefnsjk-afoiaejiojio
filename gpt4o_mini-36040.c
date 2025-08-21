//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LEN 30
#define MAX_BOOKINGS 100

typedef struct {
    int roomNumber;
    char type[20];
    int isAvailable;
} Room;

typedef struct {
    char guestName[MAX_NAME_LEN];
    int roomNumber;
} Booking;

Room rooms[MAX_ROOMS];
Booking bookings[MAX_BOOKINGS];
int bookingCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        if (i < 25) {
            strcpy(rooms[i].type, "Single");
        } else {
            strcpy(rooms[i].type, "Double");
        }
        rooms[i].isAvailable = 1; // all rooms are available at the beginning
    }
}

void displayRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isAvailable) {
            printf("Room Number: %d | Type: %s\n", rooms[i].roomNumber, rooms[i].type);
        }
    }
}

void bookRoom() {
    char guestName[MAX_NAME_LEN];
    int roomNumber;

    printf("Enter guest name: ");
    scanf(" %[^\n]", guestName);

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (!rooms[roomNumber - 1].isAvailable) {
        printf("Sorry, Room %d is already booked!\n", roomNumber);
        return;
    }

    rooms[roomNumber - 1].isAvailable = 0; // mark room as booked
    strcpy(bookings[bookingCount].guestName, guestName);
    bookings[bookingCount].roomNumber = roomNumber;
    bookingCount++;

    printf("Room %d successfully booked for %s!\n", roomNumber, guestName);
}

void cancelBooking() {
    int roomNumber;
    
    printf("Enter room number to cancel booking: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].roomNumber == roomNumber) {
            rooms[roomNumber - 1].isAvailable = 1; // mark room as available again
            printf("Booking for room %d canceled successfully!\n", roomNumber);
            // Remove the booking from the list
            for (int j = i; j < bookingCount - 1; j++) {
                bookings[j] = bookings[j + 1];
            }
            bookingCount--;
            return;
        }
    }

    printf("No booking found for room %d.\n", roomNumber);
}

void displayBookings() {
    printf("\nCurrent Bookings:\n");
    for (int i = 0; i < bookingCount; i++) {
        printf("Guest Name: %s | Room Number: %d\n", bookings[i].guestName, bookings[i].roomNumber);
    }
}

void displayMenu() {
    printf("\n--- Hotel Management System Menu ---\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Cancel a Booking\n");
    printf("4. Display All Bookings\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

int main() {
    int choice;

    initializeRooms();

    do {
        displayMenu();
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
                displayBookings();
                break;
            case 5:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 5);

    return 0;
}