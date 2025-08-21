//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_NAME_LEN 50
#define MAX_ROOMS 10

typedef struct {
    int roomNumber;
    int isBooked;
    char guestName[MAX_NAME_LEN];
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isBooked = 0;
        strcpy(hotelRooms[i].guestName, "");
    }
}

void displayWelcomeMessage() {
    printf("===================================\n");
    printf("    WELCOME TO C HOTEL SYSTEM     \n");
    printf("===================================\n");
}

void displayAvailableRooms() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isBooked == 0) {
            printf("Room %d is available\n", hotelRooms[i].roomNumber);
        }
    }
}

void checkInGuest() {
    char guestName[MAX_NAME_LEN];
    int roomNumber;
    
    printf("\nEnter Guest Name: ");
    scanf("%s", guestName);
    displayAvailableRooms();
    printf("Enter Room Number to Book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotelRooms[roomNumber - 1].isBooked) {
        printf("Invalid room number or room already booked!\n");
    } else {
        hotelRooms[roomNumber - 1].isBooked = 1;
        strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
        printf("Successfully checked in %s to room %d.\n", guestName, roomNumber);
    }
}

void checkOutGuest() {
    int roomNumber;
    
    printf("\nEnter Room Number to Check Out: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotelRooms[roomNumber - 1].isBooked == 0) {
        printf("Invalid room number or room is not booked!\n");
    } else {
        printf("Checking out %s from room %d.\n", hotelRooms[roomNumber - 1].guestName, roomNumber);
        hotelRooms[roomNumber - 1].isBooked = 0;
        strcpy(hotelRooms[roomNumber - 1].guestName, "");
    }
}

void displayRoomInfo() {
    printf("\nRoom Information:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isBooked) {
            printf("Room %d: Booked by %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        } else {
            printf("Room %d: Available\n", hotelRooms[i].roomNumber);
        }
    }
}

int main() {
    int choice;
    
    initializeRooms();
    displayWelcomeMessage();
    
    do {
        printf("\nMenu:\n");
        printf("1. Check In Guest\n");
        printf("2. Check Out Guest\n");
        printf("3. Display Room Information\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                checkInGuest();
                break;
            case 2:
                checkOutGuest();
                break;
            case 3:
                displayRoomInfo();
                break;
            case 4:
                printf("Exiting the Hotel Management System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    } while (choice != 4);
    
    return 0;
}