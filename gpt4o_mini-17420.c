//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char occupantName[MAX_NAME_LENGTH];
    int isOccupied;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int totalRooms;
} Hotel;

void initializeHotel(Hotel *hotel) {
    hotel->totalRooms = MAX_ROOMS;
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].isOccupied = 0;
        strcpy(hotel->rooms[i].occupantName, "None");
    }
}

void checkIn(Hotel *hotel) {
    int roomNumber;
    char occupantName[MAX_NAME_LENGTH];

    printf("Enter room number for check-in: ");
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel->rooms[roomNumber - 1].isOccupied) {
        printf("Room is already occupied!\n");
        return;
    }

    printf("Enter occupant name: ");
    scanf("%s", occupantName);
    hotel->rooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotel->rooms[roomNumber - 1].occupantName, occupantName);

    printf("Check-in successful for %s in room number %d.\n", occupantName, roomNumber);
}

void checkOut(Hotel *hotel) {
    int roomNumber;

    printf("Enter room number for check-out: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel->rooms[roomNumber - 1].isOccupied) {
        printf("Room is already empty!\n");
        return;
    }

    hotel->rooms[roomNumber - 1].isOccupied = 0;
    strcpy(hotel->rooms[roomNumber - 1].occupantName, "None");

    printf("Check-out successful for room number %d.\n", roomNumber);
}

void displayOccupancy(Hotel *hotel) {
    printf("\nCurrent Hotel Occupancy:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (hotel->rooms[i].isOccupied) {
            printf("Room Number: %d, Occupant: %s\n", hotel->rooms[i].roomNumber, hotel->rooms[i].occupantName);
        } else {
            printf("Room Number: %d, Status: Vacant\n", hotel->rooms[i].roomNumber);
        }
    }
}

void displayMenu() {
    printf("\nHotel Management System\n");
    printf("1. Check-In\n");
    printf("2. Check-Out\n");
    printf("3. Display Occupancy\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Hotel hotel;
    initializeHotel(&hotel);
    
    int choice;
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                checkIn(&hotel);
                break;
            case 2:
                checkOut(&hotel);
                break;
            case 3:
                displayOccupancy(&hotel);
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}