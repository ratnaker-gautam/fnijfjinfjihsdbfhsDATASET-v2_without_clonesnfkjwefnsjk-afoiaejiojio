//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isBooked; // 0 - free, 1 - booked
} Room;

void initializeRooms(Room rooms[]);
void displayRooms(const Room rooms[]);
void bookRoom(Room rooms[]);
void checkoutRoom(Room rooms[]);
void displayMenu();

int main() {
    Room rooms[MAX_ROOMS];
    int choice;

    initializeRooms(rooms);

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms(rooms);
                break;
            case 2:
                bookRoom(rooms);
                break;
            case 3:
                checkoutRoom(rooms);
                break;
            case 4:
                printf("Exiting the system. Have a great day!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void initializeRooms(Room rooms[]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0; // Initially, room is free
        strcpy(rooms[i].guestName, ""); // No guest initially
    }
}

void displayRooms(const Room rooms[]) {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isBooked == 0) {
            printf("Room %d: Available\n", rooms[i].roomNumber);
        } else {
            printf("Room %d: Booked by %s\n", rooms[i].roomNumber, rooms[i].guestName);
        }
    }
    printf("\n");
}

void bookRoom(Room rooms[]) {
    int roomNumber;
    char guestName[NAME_LENGTH];

    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (rooms[roomNumber - 1].isBooked) {
        printf("Room %d is already booked. Please choose another room.\n", roomNumber);
    } else {
        printf("Enter guest name: ");
        scanf("%s", guestName);
        rooms[roomNumber - 1].isBooked = 1;
        strcpy(rooms[roomNumber - 1].guestName, guestName);
        printf("Room %d successfully booked for %s.\n", roomNumber, guestName);
    }
}

void checkoutRoom(Room rooms[]) {
    int roomNumber;

    printf("Enter room number to checkout: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (!rooms[roomNumber - 1].isBooked) {
        printf("Room %d is already free.\n", roomNumber);
    } else {
        rooms[roomNumber - 1].isBooked = 0;
        strcpy(rooms[roomNumber - 1].guestName, "");
        printf("Room %d successfully checked out.\n", roomNumber);
    }
}

void displayMenu() {
    printf("\n=== Hotel Management System ===\n");
    printf("1. Display Available Rooms\n");
    printf("2. Book Room\n");
    printf("3. Checkout Room\n");
    printf("4. Exit\n");
    printf("==============================\n");
}