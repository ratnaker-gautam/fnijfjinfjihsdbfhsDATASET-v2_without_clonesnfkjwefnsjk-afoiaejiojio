//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 30
#define LOCATION_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isOccupied;
} Room;

typedef struct {
    char hotelName[NAME_LENGTH];
    char location[LOCATION_LENGTH];
    Room rooms[MAX_ROOMS];
    int totalRooms;
} Hotel;

void initializeHotel(Hotel *hotel, const char *name, const char *location, int totalRooms) {
    strcpy(hotel->hotelName, name);
    strcpy(hotel->location, location);
    hotel->totalRooms = totalRooms;
    
    for (int i = 0; i < totalRooms; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].isOccupied = 0;
        strcpy(hotel->rooms[i].guestName, "None");
    }
}

void displayAvailableRooms(Hotel *hotel) {
    printf("\nAvailable Rooms in %s, %s:\n", hotel->hotelName, hotel->location);
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (!hotel->rooms[i].isOccupied) {
            printf("Room Number: %d\n", hotel->rooms[i].roomNumber);
        }
    }
}

void bookRoom(Hotel *hotel, const char *guestName, int roomNumber) {
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel->rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already booked.\n", roomNumber);
    } else {
        hotel->rooms[roomNumber - 1].isOccupied = 1;
        strcpy(hotel->rooms[roomNumber - 1].guestName, guestName);
        printf("Room %d has been booked for %s.\n", roomNumber, guestName);
    }
}

void checkoutRoom(Hotel *hotel, int roomNumber) {
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel->rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not occupied.\n", roomNumber);
    } else {
        hotel->rooms[roomNumber - 1].isOccupied = 0;
        strcpy(hotel->rooms[roomNumber - 1].guestName, "None");
        printf("Room %d has been checked out successfully.\n", roomNumber);
    }
}

void displayOccupiedRooms(Hotel *hotel) {
    printf("\nOccupied Rooms in %s, %s:\n", hotel->hotelName, hotel->location);
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (hotel->rooms[i].isOccupied) {
            printf("Room Number: %d, Occupied by: %s\n", hotel->rooms[i].roomNumber, hotel->rooms[i].guestName);
        }
    }
}

void menu(Hotel *hotel) {
    int choice, roomNumber;
    char guestName[NAME_LENGTH];

    do {
        printf("\nHotel Management System for %s\n", hotel->hotelName);
        printf("1. Show Available Rooms\n");
        printf("2. Book Room\n");
        printf("3. Checkout Room\n");
        printf("4. Show Occupied Rooms\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAvailableRooms(hotel);
                break;
            case 2:
                printf("Enter guest name: ");
                scanf("%s", guestName);
                printf("Enter room number to book: ");
                scanf("%d", &roomNumber);
                bookRoom(hotel, guestName, roomNumber);
                break;
            case 3:
                printf("Enter room number to checkout: ");
                scanf("%d", &roomNumber);
                checkoutRoom(hotel, roomNumber);
                break;
            case 4:
                displayOccupiedRooms(hotel);
                break;
            case 5:
                printf("Exiting the system...\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 5);
}

int main() {
    Hotel myHotel;

    initializeHotel(&myHotel, "Seaside Resort", "Malibu", MAX_ROOMS);
    menu(&myHotel);

    return 0;
}