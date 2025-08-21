//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
        strcpy(hotel[i].guestName, ""); 
    }
}

void displayRooms() {
    printf("\nRoom Number | Guest Name       | Status\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            printf("    %2d      | %-15s | Occupied\n", hotel[i].roomNumber, hotel[i].guestName);
        } else {
            printf("    %2d      | %-15s | Available\n", hotel[i].roomNumber, "N/A");
        }
    }
}

void checkInGuest() {
    int roomId;
    char guestName[NAME_LENGTH];
    
    printf("Enter Room Number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomId);
    if (roomId < 1 || roomId > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }
    if (hotel[roomId - 1].isOccupied) {
        printf("Room is already occupied by %s.\n", hotel[roomId - 1].guestName);
        return;
    }
    
    printf("Enter Guest Name: ");
    scanf(" %[^\n]%*c", guestName);
    
    hotel[roomId - 1].isOccupied = 1;
    strcpy(hotel[roomId - 1].guestName, guestName);
    printf("Successfully checked in %s to Room %d.\n", guestName, roomId);
}

void checkOutGuest() {
    int roomId;
    
    printf("Enter Room Number to Check-out (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomId);
    if (roomId < 1 || roomId > MAX_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }
    if (!hotel[roomId - 1].isOccupied) {
        printf("Room is not occupied!\n");
        return;
    }

    printf("Successfully checked out %s from Room %d.\n", hotel[roomId - 1].guestName, roomId);
    hotel[roomId - 1].isOccupied = 0;
    strcpy(hotel[roomId - 1].guestName, "");
}

void displayMenu() {
    printf("\nWelcome to the Hotel Management System\n");
    printf("1. Display Rooms\n");
    printf("2. Check-in Guest\n");
    printf("3. Check-out Guest\n");
    printf("4. Exit\n");
}

int main() {
    int choice;
    initializeRooms();

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                displayRooms();
                break;
            case 2:
                checkInGuest();
                break;
            case 3:
                checkOutGuest();
                break;
            case 4:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice. Please select a valid option.\n");
        }
    }
    
    return 0;
}