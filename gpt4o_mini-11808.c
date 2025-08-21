//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define NAME_LENGTH 100

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;  // 0 means available
        strcpy(hotel[i].guestName, ""); // No guest initially
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isOccupied) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
}

void bookRoom() {
    int roomChoice;
    char guest[NAME_LENGTH];

    displayAvailableRooms();
    printf("Enter the room number you want to book: ");
    scanf("%d", &roomChoice);

    if (roomChoice < 1 || roomChoice > MAX_ROOMS || hotel[roomChoice - 1].isOccupied) {
        printf("Invalid room number or room already booked.\n");
        return;
    }

    printf("Enter the guest name: ");
    getchar(); // clear newline character from buffer
    fgets(guest, NAME_LENGTH, stdin);
    guest[strcspn(guest, "\n")] = 0; // remove newline character

    hotel[roomChoice - 1].isOccupied = 1;
    strcpy(hotel[roomChoice - 1].guestName, guest);
    printf("Room %d successfully booked for %s!\n", roomChoice, guest);
}

void checkoutRoom() {
    int roomChoice;

    printf("Enter the room number you want to checkout: ");
    scanf("%d", &roomChoice);

    if (roomChoice < 1 || roomChoice > MAX_ROOMS || !hotel[roomChoice - 1].isOccupied) {
        printf("Invalid room number or room not booked.\n");
        return;
    }
    
    hotel[roomChoice - 1].isOccupied = 0;
    strcpy(hotel[roomChoice - 1].guestName, "");
    printf("Room %d checked out successfully!\n", roomChoice);
}

void viewBookings() {
    printf("Current Bookings:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            printf("Room Number: %d, Guest Name: %s\n", hotel[i].roomNumber, hotel[i].guestName);
        }
    }
}

void displayMenu() {
    printf("\n=== Welcome to the Hotel Management System ===\n");
    printf("1. View Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Checkout of a Room\n");
    printf("4. View Current Bookings\n");
    printf("5. Exit\n");
    printf("=============================================\n");
}

int main() {
    int choice;
    initializeHotel();

    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkoutRoom();
                break;
            case 4:
                viewBookings();
                break;
            case 5:
                printf("Thank you for using the Hotel Management System!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}