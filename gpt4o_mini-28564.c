//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isAvailable;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms();
void checkInGuest();
void checkOutGuest();
void displayRooms();
void displayRoomStatus(int roomNumber);

int main() {
    int choice;
    
    initializeRooms();

    while (1) {
        printf("\nHotel Management System\n");
        printf("1. Check In Guest\n");
        printf("2. Check Out Guest\n");
        printf("3. Display Current Reservations\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                checkInGuest();
                break;
            case 2:
                checkOutGuest();
                break;
            case 3:
                displayRooms();
                break;
            case 4:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isAvailable = 1; // Initially all rooms are available
        strcpy(hotel[i].guestName, ""); // Empty name for available rooms
    }
}

void checkInGuest() {
    int roomNumber;
    char guestName[NAME_LENGTH];

    printf("Enter room number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (!hotel[roomNumber - 1].isAvailable) {
        printf("Room %d is already occupied.\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]s", guestName); // Read string with spaces

    hotel[roomNumber - 1].isAvailable = 0;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    printf("Guest %s checked in to room %d\n", guestName, roomNumber);
}

void checkOutGuest() {
    int roomNumber;

    printf("Enter room number (1-%d) to check out: ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }

    if (hotel[roomNumber - 1].isAvailable) {
        printf("Room %d is already available, no guest to check out.\n", roomNumber);
        return;
    }

    printf("Guest %s checked out from room %d\n", hotel[roomNumber - 1].guestName, roomNumber);
    hotel[roomNumber - 1].isAvailable = 1;
    strcpy(hotel[roomNumber - 1].guestName, ""); // Clear guest name
}

void displayRooms() {
    printf("\nCurrent Reservations:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isAvailable) {
            printf("Room %d: Occupied by %s\n", hotel[i].roomNumber, hotel[i].guestName);
        } else {
            printf("Room %d: Available\n", hotel[i].roomNumber);
        }
    }
}