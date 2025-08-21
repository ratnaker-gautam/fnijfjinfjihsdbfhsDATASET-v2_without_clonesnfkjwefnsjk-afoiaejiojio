//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define NAME_LENGTH 50
#define ROOM_COUNT 10

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isOccupied;
} Room;

Room hotelRooms[ROOM_COUNT];

void initializeRooms() {
    for (int i = 0; i < ROOM_COUNT; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0; // Set all rooms to unoccupied
        strcpy(hotelRooms[i].guestName, ""); // Clear guest names
    }
}

void addGuest() {
    char guestName[NAME_LENGTH];
    int roomNumber;

    printf("Enter guest name: ");
    fgets(guestName, NAME_LENGTH, stdin);
    guestName[strcspn(guestName, "\n")] = 0; // Remove newline character

    printf("Enter room number (1-%d): ", ROOM_COUNT);
    scanf("%d", &roomNumber);
    getchar(); // Clear newline character from input buffer

    // Check if room number is valid and available
    if (roomNumber < 1 || roomNumber > ROOM_COUNT || hotelRooms[roomNumber - 1].isOccupied) {
        printf("Room is either invalid or already occupied.\n");
        return;
    }

    // Assign the guest to the room
    strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
    hotelRooms[roomNumber - 1].isOccupied = 1;

    printf("Guest %s added to room %d.\n", guestName, roomNumber);
}

void displayGuests() {
    printf("\nCurrent Guests in the Hotel:\n");
    for (int i = 0; i < ROOM_COUNT; i++) {
        if (hotelRooms[i].isOccupied) {
            printf("Room %d: %s\n", hotelRooms[i].roomNumber, hotelRooms[i].guestName);
        }
    }
}

void checkRoomAvailability() {
    printf("\nAvailable Rooms:\n");
    for (int i = 0; i < ROOM_COUNT; i++) {
        if (!hotelRooms[i].isOccupied) {
            printf("Room %d is available.\n", hotelRooms[i].roomNumber);
        }
    }
}

void removeGuest() {
    int roomNumber;
    printf("Enter room number to remove guest from (1-%d): ", ROOM_COUNT);
    scanf("%d", &roomNumber);
    getchar(); // Clear newline character from input buffer

    if (roomNumber < 1 || roomNumber > ROOM_COUNT || !hotelRooms[roomNumber - 1].isOccupied) {
        printf("Invalid room number or no guest to remove.\n");
        return;
    }

    printf("Removing guest %s from room %d.\n", hotelRooms[roomNumber - 1].guestName, roomNumber);
    hotelRooms[roomNumber - 1].isOccupied = 0;
    strcpy(hotelRooms[roomNumber - 1].guestName, ""); // Clear guest name
}

void menu() {
    int choice;
    do {
        printf("\nHotel Management System Menu:\n");
        printf("1. Add Guest\n");
        printf("2. Display Guests\n");
        printf("3. Check Room Availability\n");
        printf("4. Remove Guest\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character from input buffer

        switch (choice) {
            case 1:
                addGuest();
                break;
            case 2:
                displayGuests();
                break;
            case 3:
                checkRoomAvailability();
                break;
            case 4:
                removeGuest();
                break;
            case 5:
                printf("Exiting the system. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 5);
}

int main() {
    initializeRooms();
    menu();
    return 0;
}