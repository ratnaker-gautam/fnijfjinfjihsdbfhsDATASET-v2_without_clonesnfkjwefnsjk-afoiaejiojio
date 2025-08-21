//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define ROOM_COUNT 10

typedef struct {
    int roomNumber;
    char guestName[50];
    int isOccupied;
} Room;

Room rooms[ROOM_COUNT];

void initializeRooms() {
    for (int i = 0; i < ROOM_COUNT; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0;
        strcpy(rooms[i].guestName, "");
    }
}

void checkAvailability() {
    printf("\nRoom Availability:\n");
    for (int i = 0; i < ROOM_COUNT; i++) {
        if (!rooms[i].isOccupied) {
            printf("Room %d is available.\n", rooms[i].roomNumber);
        } else {
            printf("Room %d is occupied by %s.\n", rooms[i].roomNumber, rooms[i].guestName);
        }
    }
}

void addGuest() {
    char name[50];
    printf("Enter guest name: ");
    scanf(" %[^\n]", name);

    for (int i = 0; i < ROOM_COUNT; i++) {
        if (!rooms[i].isOccupied) {
            rooms[i].isOccupied = 1;
            strcpy(rooms[i].guestName, name);
            printf("Guest %s has been added to room %d.\n", name, rooms[i].roomNumber);
            return;
        }
    }
    printf("No rooms available!\n");
}

void viewGuests() {
    printf("\nRegistered Guests:\n");
    for (int i = 0; i < ROOM_COUNT; i++) {
        if (rooms[i].isOccupied) {
            printf("Room %d: %s\n", rooms[i].roomNumber, rooms[i].guestName);
        }
    }
}

void checkoutGuest() {
    int roomNumber;
    printf("Enter room number to checkout: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber > 0 && roomNumber <= ROOM_COUNT) {
        if (rooms[roomNumber - 1].isOccupied) {
            printf("Checking out guest %s from room %d.\n", rooms[roomNumber - 1].guestName, roomNumber);
            rooms[roomNumber - 1].isOccupied = 0;
            strcpy(rooms[roomNumber - 1].guestName, "");
        } else {
            printf("Room %d is already vacant.\n", roomNumber);
        }
    } else {
        printf("Invalid room number.\n");
    }
}

int main() {
    initializeRooms();
    
    int choice;
    do {
        printf("\nHotel Management System\n");
        printf("1. Check Availability\n");
        printf("2. Add Guest\n");
        printf("3. View Guests\n");
        printf("4. Checkout Guest\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                checkAvailability();
                break;
            case 2:
                addGuest();
                break;
            case 3:
                viewGuests();
                break;
            case 4:
                checkoutGuest();
                break;
            case 5:
                printf("Exiting the system. Have a good day!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}