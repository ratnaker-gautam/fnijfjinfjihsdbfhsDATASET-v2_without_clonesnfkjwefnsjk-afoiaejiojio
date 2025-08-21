//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isBooked;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0; // 0 if not booked, 1 if booked
        strcpy(rooms[i].guestName, "");
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked == 0) {
            printf("Room %d is available.\n", rooms[i].roomNumber);
        }
    }
    printf("\n");
}

void bookRoom() {
    int roomNumber;
    char guestName[NAME_LENGTH];

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (rooms[roomNumber - 1].isBooked == 1) {
        printf("Room %d is already booked.\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    scanf("%s", guestName);
    
    rooms[roomNumber - 1].isBooked = 1;
    strcpy(rooms[roomNumber - 1].guestName, guestName);
    printf("Room %d booked successfully for %s.\n", roomNumber, guestName);
    printf("\n");
}

void checkoutRoom() {
    int roomNumber;

    printf("Enter room number to checkout: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (rooms[roomNumber - 1].isBooked == 0) {
        printf("Room %d is not booked.\n", roomNumber);
        return;
    }

    rooms[roomNumber - 1].isBooked = 0;
    strcpy(rooms[roomNumber - 1].guestName, "");
    printf("Room %d checked out successfully.\n", roomNumber);
    printf("\n");
}

void displayMenu() {
    printf("Hotel Management System\n");
    printf("1. View Available Rooms\n");
    printf("2. Book a Room\n");
    printf("3. Checkout Room\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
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
                checkoutRoom();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n\n");
        }
    }
    return 0;
}