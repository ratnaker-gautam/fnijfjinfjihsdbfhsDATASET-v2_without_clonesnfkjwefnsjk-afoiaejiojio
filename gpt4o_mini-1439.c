//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: calm
#include <stdio.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];
    int isOccupied;
} Room;

Room hotel[MAX_ROOMS];

void initializeRooms() {
    for(int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
        strcpy(hotel[i].guestName, "");
    }
}

void displayRoomStatus() {
    printf("\nRoom Status:\n");
    for(int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            printf("Room %d: Occupied by %s\n", hotel[i].roomNumber, hotel[i].guestName);
        } else {
            printf("Room %d: Available\n", hotel[i].roomNumber);
        }
    }
}

void checkInGuest() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];

    printf("Enter room number (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid room number.\n");
        return;
    }
    
    if (hotel[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied.\n", roomNumber);
        return;
    }
    
    printf("Enter guest name: ");
    scanf("%s", guestName);

    hotel[roomNumber - 1].isOccupied = 1;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    
    printf("Check-in successful! Guest %s is now in room %d.\n", guestName, roomNumber);
}

void checkOutGuest() {
    int roomNumber;

    printf("Enter room number to check out (1 to %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is already empty.\n");
        return;
    }

    hotel[roomNumber - 1].isOccupied = 0;
    strcpy(hotel[roomNumber - 1].guestName, "");
    
    printf("Guest checked out from room %d successfully.\n", roomNumber);
}

void menu() {
    int choice;
    do {
        printf("\nHotel Management System\n");
        printf("1. Check In Guest\n");
        printf("2. Check Out Guest\n");
        printf("3. Display Room Status\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                checkInGuest();
                break;
            case 2:
                checkOutGuest();
                break;
            case 3:
                displayRoomStatus();
                break;
            case 4:
                printf("Exiting the system. Have a good day!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while(choice != 4);
}

int main() {
    initializeRooms();
    menu();
    return 0;
}