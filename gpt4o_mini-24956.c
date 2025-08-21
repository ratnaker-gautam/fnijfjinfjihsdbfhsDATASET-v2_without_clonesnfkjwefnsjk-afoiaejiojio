//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ROOMS 10
#define MAX_NAME_LEN 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LEN];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0; // 0 signifies unoccupied
    }
}

void viewRooms() {
    printf("\nList of Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s\n", hotel[i].roomNumber, hotel[i].isOccupied ? "Occupied" : "Available");
    }
}

void checkIn() {
    int roomIndex;
    char guest[MAX_NAME_LEN];

    printf("Enter the room number to check in (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomIndex);
    
    if (roomIndex < 1 || roomIndex > MAX_ROOMS || hotel[roomIndex - 1].isOccupied) {
        printf("Invalid room number or room already occupied.\n");
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guest);

    hotel[roomIndex - 1].isOccupied = 1;
    strncpy(hotel[roomIndex - 1].guestName, guest, MAX_NAME_LEN);
    printf("Guest %s has been checked into room %d.\n", hotel[roomIndex - 1].guestName, roomIndex);
}

void checkOut() {
    int roomIndex;

    printf("Enter the room number to check out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomIndex);
    
    if (roomIndex < 1 || roomIndex > MAX_ROOMS || !hotel[roomIndex - 1].isOccupied) {
        printf("Invalid room number or room already unoccupied.\n");
        return;
    }

    printf("Guest %s has checked out from room %d.\n", hotel[roomIndex - 1].guestName, roomIndex);
    hotel[roomIndex - 1].isOccupied = 0;
    memset(hotel[roomIndex - 1].guestName, 0, MAX_NAME_LEN);
}

void menu() {
    printf("\nWelcome to the Baker Street Hotel Management System!\n");
    printf("1. View Rooms\n");
    printf("2. Check In\n");
    printf("3. Check Out\n");
    printf("4. Exit\n");
}

int main() {
    int choice;

    initializeRooms();

    while (1) {
        menu();
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                viewRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                printf("Thank you for using the Baker Street Hotel Management System. Farewell!\n");
                exit(0);
            default:
                printf("Invalid choice! Please select again.\n");
        }
    }

    return 0;
}