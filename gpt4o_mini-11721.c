//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100

typedef struct {
    int roomNumber;
    char guestName[50];
    int isOccupied;
} Room;

Room hotelRooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotelRooms[i].roomNumber = i + 1;
        hotelRooms[i].isOccupied = 0; // All rooms are initially unoccupied
        strcpy(hotelRooms[i].guestName, ""); // No guest initially
    }
}

void displayRooms() {
    printf("Room Number | Occupied | Guest Name\n");
    printf("-------------------------------------\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("%11d | %8s | %s\n", hotelRooms[i].roomNumber,
               hotelRooms[i].isOccupied ? "Yes" : "No", 
               hotelRooms[i].isOccupied ? hotelRooms[i].guestName : "N/A");
    }
    printf("-------------------------------------\n");
}

void checkIn() {
    int roomNumber;
    char guestName[50];

    printf("Enter Room Number (1 - %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || hotelRooms[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is already occupied!\n");
        return;
    }

    printf("Enter Guest Name: ");
    scanf(" %[^\n]s", guestName); // reads string with spaces
    hotelRooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotelRooms[roomNumber - 1].guestName, guestName);
    printf("Checked in %s to room %d successfully!\n", guestName, roomNumber);
}

void checkOut() {
    int roomNumber;

    printf("Enter Room Number to Check Out (1 - %d): ", MAX_ROOMS);
    scanf("%d", &roomNumber);
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !hotelRooms[roomNumber - 1].isOccupied) {
        printf("Invalid room number or room is not occupied!\n");
        return;
    }

    printf("Checked out %s from room %d successfully!\n", 
           hotelRooms[roomNumber - 1].guestName, roomNumber);
    hotelRooms[roomNumber - 1].isOccupied = 0;
    strcpy(hotelRooms[roomNumber - 1].guestName, ""); // Reset guest name
}

void searchGuest() {
    char guestName[50];
    int found = 0;

    printf("Enter Guest Name to Search: ");
    scanf(" %[^\n]s", guestName); // reads string with spaces
    printf("Searching for %s in rooms...\n", guestName);

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotelRooms[i].isOccupied && strcmp(hotelRooms[i].guestName, guestName) == 0) {
            printf("%s found in room %d.\n", guestName, hotelRooms[i].roomNumber);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("%s is not currently checked in.\n", guestName);
    }
}

int main() {
    int choice;
    initializeRooms();

    do {
        printf("\n=== Welcome to the Hotel Management System ===\n");
        printf("1. Display Room Status\n");
        printf("2. Check In\n");
        printf("3. Check Out\n");
        printf("4. Search Guest\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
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
                searchGuest();
                break;
            case 5:
                printf("Exiting the system. Have a great day!\n");
                break;
            default:
                printf("Invalid option! Please choose a valid option.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}