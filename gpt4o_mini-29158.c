//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    int isBooked;
    char guestName[MAX_NAME_LENGTH];
} Room;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char contactNumber[15];
} Guest;

Room rooms[MAX_ROOMS];
int roomCount = 0;

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isBooked = 0;
        strcpy(rooms[i].guestName, "None");
    }
    roomCount = MAX_ROOMS;
}

void displayRooms() {
    printf("Room Number\tStatus\t\tGuest Name\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < roomCount; i++) {
        printf("%d\t\t%s\t%s\n", 
            rooms[i].roomNumber, 
            rooms[i].isBooked ? "Booked" : "Available", 
            rooms[i].isBooked ? rooms[i].guestName : "None");
    }
}

void bookRoom() {
    int roomNumber;
    Guest guest;

    printf("Enter Guest Name: ");
    scanf("%s", guest.name);
    
    printf("Enter Contact Number: ");
    scanf("%s", guest.contactNumber);

    printf("Enter Room Number to Book: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > roomCount) {
        printf("Invalid room number!\n");
        return;
    }

    if (rooms[roomNumber - 1].isBooked) {
        printf("Room is already booked!\n");
    } else {
        rooms[roomNumber - 1].isBooked = 1;
        strcpy(rooms[roomNumber - 1].guestName, guest.name);
        printf("Room %d has been successfully booked for %s.\n", roomNumber, guest.name);
    }
}

void checkoutRoom() {
    int roomNumber;

    printf("Enter Room Number to Checkout: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > roomCount) {
        printf("Invalid room number!\n");
        return;
    }

    if (!rooms[roomNumber - 1].isBooked) {
        printf("Room is not booked!\n");
    } else {
        rooms[roomNumber - 1].isBooked = 0;
        strcpy(rooms[roomNumber - 1].guestName, "None");
        printf("Room %d has been checked out successfully.\n", roomNumber);
    }
}

void searchRoom() {
    int roomNumber;

    printf("Enter Room Number to Search: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > roomCount) {
        printf("Invalid room number!\n");
        return;
    }

    if (rooms[roomNumber - 1].isBooked) {
        printf("Room %d is booked by %s.\n", roomNumber, rooms[roomNumber - 1].guestName);
    } else {
        printf("Room %d is available.\n", roomNumber);
    }
}

int main() {
    int choice;

    initializeRooms();

    do {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Rooms\n");
        printf("2. Book Room\n");
        printf("3. Checkout Room\n");
        printf("4. Search Room\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                bookRoom();
                break;
            case 3:
                checkoutRoom();
                break;
            case 4:
                searchRoom();
                break;
            case 5:
                printf("Exiting program. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}