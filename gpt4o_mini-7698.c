//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LEN 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int isBooked;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0;
        strcpy(hotel[i].guestName, "");
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isBooked) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
    printf("\n");
}

void bookRoom() {
    int roomNumber;
    char guestName[MAX_NAME_LEN];

    printf("Enter Room Number to Book: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (hotel[roomNumber - 1].isBooked) {
        printf("Sorry, Room Number %d is already booked!\n", roomNumber);
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]", guestName);  // Read string with spaces

    hotel[roomNumber - 1].isBooked = 1;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    printf("Room Number %d has been successfully booked for %s!\n", roomNumber, guestName);
}

void displayBookings() {
    printf("\nCurrent Bookings:\n");
    int found = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked) {
            printf("Room Number: %d, Guest Name: %s\n", hotel[i].roomNumber, hotel[i].guestName);
            found = 1;
        }
    }
    if (!found) {
        printf("No current bookings found.\n");
    }
    printf("\n");
}

void cancelBooking() {
    int roomNumber;

    printf("Enter Room Number to Cancel Booking: ");
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (!hotel[roomNumber - 1].isBooked) {
        printf("Room Number %d is not booked!\n", roomNumber);
        return;
    }

    hotel[roomNumber - 1].isBooked = 0;
    strcpy(hotel[roomNumber - 1].guestName, "");
    printf("Booking for Room Number %d has been successfully canceled!\n", roomNumber);
}

void showMenu() {
    printf("\n*** Welcome to Happy Hotel Management System ***\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Display Current Bookings\n");
    printf("4. Cancel a Booking\n");
    printf("5. Exit\n");
    printf("Please choose an option: ");
}

int main() {
    int choice;

    initializeRooms();

    while (1) {
        showMenu();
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
                cancelBooking();
                break;
            case 5:
                printf("Thank you for using Happy Hotel Management System. Have a great day!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select a valid option.\n");
        }
    }

    return 0;
}