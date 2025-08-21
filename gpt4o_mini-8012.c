//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: detailed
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

void initializeHotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel[i].roomNumber = i + 1;
        hotel[i].isOccupied = 0;
        strcpy(hotel[i].guestName, ""); // Initialize guest name to empty
    }
}

void addGuest() {
    int roomNumber;
    char guestName[MAX_NAME_LENGTH];

    printf("Enter room number (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is already occupied.\n");
        return;
    }

    printf("Enter guest name: ");
    scanf(" %[^\n]", guestName); // Read a line of input including spaces

    hotel[roomNumber - 1].isOccupied = 1;
    strcpy(hotel[roomNumber - 1].guestName, guestName);
    printf("Guest '%s' added to room number %d\n", guestName, roomNumber);
}

void displayGuests() {
    printf("Room Number\tGuest Name\n");
    printf("-----------\t-----------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel[i].isOccupied) {
            printf("%d\t\t%s\n", hotel[i].roomNumber, hotel[i].guestName);
        }
    }
}

void checkAvailability() {
    // Count available and occupied rooms
    int availableRooms = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (!hotel[i].isOccupied) {
            availableRooms++;
        }
    }
    printf("Total available rooms: %d out of %d\n", availableRooms, MAX_ROOMS);
}

void removeGuest() {
    int roomNumber;

    printf("Enter room number to remove guest (1-%d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);

    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotel[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is already empty.\n");
        return;
    }

    printf("Removing guest '%s' from room number %d\n", hotel[roomNumber - 1].guestName, roomNumber);
    hotel[roomNumber - 1].isOccupied = 0;
    strcpy(hotel[roomNumber - 1].guestName, "");
}

int main() {
    int choice;

    initializeHotel();

    do {
        printf("\nHotel Management System\n");
        printf("1. Add Guest\n");
        printf("2. Display Guests\n");
        printf("3. Check Room Availability\n");
        printf("4. Remove Guest\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addGuest();
                break;
            case 2:
                displayGuests();
                break;
            case 3:
                checkAvailability();
                break;
            case 4:
                removeGuest();
                break;
            case 5:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}