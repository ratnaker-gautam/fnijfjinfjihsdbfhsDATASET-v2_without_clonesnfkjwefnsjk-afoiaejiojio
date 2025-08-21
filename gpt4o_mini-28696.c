//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isBooked; // 0: not booked, 1: booked
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isBooked = 0;
        strcpy(hotel[i].guestName, "");
    }
}

void bookRoom() {
    int roomNumber;
    printf("Enter room number to book (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[roomNumber - 1].isBooked) {
        printf("Room %d is already booked.\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    getchar(); // consume newline
    fgets(hotel[roomNumber - 1].guestName, NAME_LENGTH, stdin);
    hotel[roomNumber - 1].guestName[strcspn(hotel[roomNumber - 1].guestName, "\n")] = 0; // remove newline
    hotel[roomNumber - 1].isBooked = 1;
    printf("Room %d booked successfully for %s.\n", roomNumber, hotel[roomNumber - 1].guestName);
}

void checkOutRoom() {
    int roomNumber;
    printf("Enter room number to checkout (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel[roomNumber - 1].isBooked) {
        printf("Room %d is not booked.\n", roomNumber);
        return;
    }

    hotel[roomNumber - 1].isBooked = 0;
    strcpy(hotel[roomNumber - 1].guestName, "");
    printf("Room %d checked out successfully.\n", roomNumber);
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isBooked) {
            printf("Room %d\n", hotel[i].roomNumber);
        }
    }
}

void displayBookedRooms() {
    printf("Booked Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isBooked) {
            printf("Room %d is booked by %s\n", hotel[i].roomNumber, hotel[i].guestName);
        }
    }
}

void displayMenu() {
    printf("\nHotel Management System\n");
    printf("1. Book Room\n");
    printf("2. Checkout Room\n");
    printf("3. Display Available Rooms\n");
    printf("4. Display Booked Rooms\n");
    printf("5. Exit\n");
}

int main() {
    int choice;
    initializeRooms();

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                bookRoom();
                break;
            case 2:
                checkOutRoom();
                break;
            case 3:
                displayAvailableRooms();
                break;
            case 4:
                displayBookedRooms();
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}