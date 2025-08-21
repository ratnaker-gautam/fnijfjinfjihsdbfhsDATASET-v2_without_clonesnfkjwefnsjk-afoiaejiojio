//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
        strcpy(hotel[i].guestName, "");
    }
}

void displayRooms() {
    printf("\nRoom Number\tGuest Name\tStatus\n");
    printf("--------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", hotel[i].roomNumber,
               hotel[i].isOccupied ? hotel[i].guestName : "Vacant",
               hotel[i].isOccupied ? "Occupied" : "Available");
    }
}

void checkIn() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];

    printf("Enter room number (1-100): ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is already occupied!\n");
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guestName);
    
    hotel[roomNumber - 1].isOccupied = 1;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    printf("Checked in successfully!\n");
}

void checkOut() {
    int roomNumber;

    printf("Enter room number to check out (1-100): ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is not occupied!\n");
        return;
    }

    hotel[roomNumber - 1].isOccupied = 0;
    strcpy(hotel[roomNumber - 1].guestName, "");
    printf("Checked out successfully!\n");
}

void searchRoom() {
    int roomNumber;

    printf("Enter room number to search (1-100): ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel[roomNumber - 1].isOccupied) {
        printf("Room %d is occupied by %s.\n", roomNumber, hotel[roomNumber - 1].guestName);
    } else {
        printf("Room %d is vacant.\n", roomNumber);
    }
}

void menu() {
    int choice;
    do {
        printf("\nHotel Management System\n");
        printf("1. Display all rooms\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. Search Room\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                searchRoom();
                break;
            case 5:
                printf("Exiting system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 5);
}

int main() {
    initHotel();
    menu();
    return 0;
}