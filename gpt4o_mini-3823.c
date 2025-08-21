//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LEN 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LEN];
    int isOccupied;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0;
        strcpy(rooms[i].guestName, "None");
    }
}

void displayRooms() {
    printf("Room Number\tGuest Name\tStatus\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%d\t\t%s\t\t%s\n", rooms[i].roomNumber, rooms[i].guestName, 
               rooms[i].isOccupied ? "Occupied" : "Available");
    }
}

void checkIn() {
    int roomNumber;
    char guestName[NAME_LEN];

    displayRooms();
    printf("Enter room number for check-in: ");
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for zero-based indexing

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (rooms[roomNumber].isOccupied) {
        printf("Room already occupied by %s.\n", rooms[roomNumber].guestName);
        return;
    }

    printf("Enter guest name: ");
    scanf("%s", guestName);
    strcpy(rooms[roomNumber].guestName, guestName);
    rooms[roomNumber].isOccupied = 1;
    printf("Check-in successful for %s in Room %d.\n", guestName, roomNumber + 1);
}

void checkOut() {
    int roomNumber;

    displayRooms();
    printf("Enter room number for check-out: ");
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for zero-based indexing

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (!rooms[roomNumber].isOccupied) {
        printf("Room %d is not occupied.\n", roomNumber + 1);
        return;
    }

    printf("Guest %s has checked out from Room %d.\n", rooms[roomNumber].guestName, roomNumber + 1);
    rooms[roomNumber].isOccupied = 0;
    strcpy(rooms[roomNumber].guestName, "None");
}

void findRoom() {
    int roomNumber;
    printf("Enter room number to find: ");
    scanf("%d", &roomNumber);
    roomNumber--; // Adjust for zero-based indexing

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (rooms[roomNumber].isOccupied) {
        printf("Room %d is occupied by %s.\n", roomNumber + 1, rooms[roomNumber].guestName);
    } else {
        printf("Room %d is available.\n", roomNumber + 1);
    }
}

void displayMenu() {
    printf("\nHotel Management System\n");
    printf("1. Display Rooms\n");
    printf("2. Check-In\n");
    printf("3. Check-Out\n");
    printf("4. Find Room\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    initializeRooms();
    int option;

    while (1) {
        displayMenu();
        scanf("%d", &option);
        
        switch (option) {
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
                findRoom();
                break;
            case 5:
                printf("Exiting system.\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
    
    return 0;
}