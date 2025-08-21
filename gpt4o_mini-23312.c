//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_NAME_LENGTH 100

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int isBooked;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0;
        strcpy(rooms[i].guestName, ""); // Empty guest name
    }
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked == 0) {
            printf("Room %d\n", rooms[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (rooms[roomNumber - 1].isBooked) {
        printf("Room %d is already booked.\n", roomNumber);
    } else {
        printf("Enter guest name: ");
        scanf(" %[^\n]", guestName); // Reading string with spaces
        rooms[roomNumber - 1].isBooked = 1;
        strcpy(rooms[roomNumber - 1].guestName, guestName);
        printf("Room %d has been booked for %s.\n", roomNumber, guestName);
    }
}

void cancelBooking() {
    int roomNumber;

    printf("Enter room number to cancel booking: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!rooms[roomNumber - 1].isBooked) {
        printf("Room %d is not booked.\n", roomNumber);
    } else {
        rooms[roomNumber - 1].isBooked = 0;
        strcpy(rooms[roomNumber - 1].guestName, ""); // Clear guest name
        printf("Booking for room %d has been canceled.\n", roomNumber);
    }
}

void showRoomDetails() {
    printf("\nRoom Details:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d - ", rooms[i].roomNumber);
        if (rooms[i].isBooked) {
            printf("Booked by %s\n", rooms[i].guestName);
        } else {
            printf("Available\n");
        }
    }
}

void showMenu() {
    printf("\nHotel Management System Menu:\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Cancel a Booking\n");
    printf("4. Show All Room Details\n");
    printf("5. Exit\n");
}

int main() {
    int choice;
    initializeRooms();

    do {
        showMenu();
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
                cancelBooking();
                break;
            case 4:
                showRoomDetails();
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