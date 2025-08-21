//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int occupancy; // 0 - vacant, 1 - occupied
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].occupancy = 0; // All rooms are vacant
        strcpy(rooms[i].guestName, "");
    }
}

void displayRooms() {
    printf("Room Number\tGuest Name\tOccupancy\n");
    printf("-------------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].occupancy == 1) {
            printf("%d\t\t%s\t\tOccupied\n", rooms[i].roomNumber, rooms[i].guestName);
        } else {
            printf("%d\t\t-\t\tVacant\n", rooms[i].roomNumber);
        }
    }
}

void checkIn() {
    int roomNumber;
    char guestName[NAME_LENGTH];
    printf("Enter room number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || rooms[roomNumber - 1].occupancy == 1) {
        printf("Invalid room number or room is already occupied.\n");
        return;
    }
    printf("Enter guest name: ");
    scanf("%s", guestName);
    rooms[roomNumber - 1].occupancy = 1;
    strcpy(rooms[roomNumber - 1].guestName, guestName);
    printf("Check-in successful for %s in room %d.\n", guestName, roomNumber);
}

void checkOut() {
    int roomNumber;
    printf("Enter room number to check-out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || rooms[roomNumber - 1].occupancy == 0) {
        printf("Invalid room number or room is already vacant.\n");
        return;
    }
    printf("Guest %s has checked out from room %d.\n", rooms[roomNumber - 1].guestName, roomNumber);
    rooms[roomNumber - 1].occupancy = 0;
    strcpy(rooms[roomNumber - 1].guestName, "");
}

void menu() {
    int choice;
    while (1) {
        printf("\n=== Hotel Management System ===\n");
        printf("1. Display Rooms\n");
        printf("2. Check-In\n");
        printf("3. Check-Out\n");
        printf("4. Exit\n");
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
                printf("Exiting the system.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    initializeRooms();
    menu();
    return 0;
}