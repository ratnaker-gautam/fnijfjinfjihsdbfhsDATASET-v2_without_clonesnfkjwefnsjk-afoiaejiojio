//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50
#define ADDRESS_LENGTH 100

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    char guestAddress[ADDRESS_LENGTH];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for(int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0; // 0 means unoccupied
        strcpy(hotel[i].guestName, "");
        strcpy(hotel[i].guestAddress, "");
    }
}

void displayAvailableRooms() {
    printf("Available Rooms:\n");
    for(int i = 0; i < MAX_ROOMS; i++) {
        if(!hotel[i].isOccupied) {
            printf("Room Number: %d\n", hotel[i].roomNumber);
        }
    }
}

void checkIn() {
    int roomNumber;
    char guestName[NAME_LENGTH];
    char guestAddress[ADDRESS_LENGTH];

    printf("Enter room number for check-in: ");
    scanf("%d", &roomNumber);
    if(roomNumber < 1 || roomNumber > MAX_ROOMS || hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is already occupied.\n");
        return;
    }
    
    printf("Enter guest name: ");
    scanf(" %[^\n]", guestName);
    printf("Enter guest address: ");
    scanf(" %[^\n]", guestAddress);

    hotel[roomNumber - 1].isOccupied = 1;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    strcpy(hotel[roomNumber - 1].guestAddress, guestAddress);

    printf("Check-in successful for %s in room %d.\n", guestName, roomNumber);
}

void checkOut() {
    int roomNumber;
    printf("Enter room number for check-out: ");
    scanf("%d", &roomNumber);
    if(roomNumber < 1 || roomNumber > MAX_ROOMS || !hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is not occupied.\n");
        return;
    }

    hotel[roomNumber - 1].isOccupied = 0;
    printf("Check-out successful for %s from room %d.\n", hotel[roomNumber - 1].guestName, roomNumber);
    strcpy(hotel[roomNumber - 1].guestName, "");
    strcpy(hotel[roomNumber - 1].guestAddress, "");
}

void displayOccupiedRooms() {
    printf("Occupied Rooms:\n");
    for(int i = 0; i < MAX_ROOMS; i++) {
        if(hotel[i].isOccupied) {
            printf("Room Number: %d, Guest Name: %s, Guest Address: %s\n", 
                   hotel[i].roomNumber, hotel[i].guestName, hotel[i].guestAddress);
        }
    }
}

void menu() {
    int choice;
    while(1) {
        printf("\n--- Hotel Management System ---\n");
        printf("1. Display Available Rooms\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. Display Occupied Rooms\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                displayAvailableRooms();
                break;
            case 2:
                checkIn();
                break;
            case 3:
                checkOut();
                break;
            case 4:
                displayOccupiedRooms();
                break;
            case 5:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
}

int main() {
    initializeRooms();
    menu();
    return 0;
}