//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100

typedef struct {
    int roomNumber;
    char guestName[50];
    int isOccupied;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int totalRooms;
} Hotel;

void initializeHotel(Hotel *hotel) {
    hotel->totalRooms = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].isOccupied = 0;
    }
}

void addRoom(Hotel *hotel) {
    if (hotel->totalRooms < MAX_ROOMS) {
        hotel->totalRooms++;
        printf("Room %d added successfully.\n", hotel->totalRooms);
    } else {
        printf("Cannot add more rooms. Maximum limit reached.\n");
    }
}

void bookRoom(Hotel *hotel) {
    int roomNumber;
    char guestName[50];
    printf("Enter room number to book: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number!\n");
        return;
    }

    if (hotel->rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is already occupied!\n", roomNumber);
    } else {
        printf("Enter guest name: ");
        scanf("%s", guestName);
        
        hotel->rooms[roomNumber - 1].isOccupied = 1;
        strcpy(hotel->rooms[roomNumber - 1].guestName, guestName);
        printf("Room %d booked for %s successfully.\n", roomNumber, guestName);
    }
}

void checkoutRoom(Hotel *hotel) {
    int roomNumber;
    printf("Enter room number to check out: ");
    scanf("%d", &roomNumber);
    
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number!\n");
        return;
    }

    if (!hotel->rooms[roomNumber - 1].isOccupied) {
        printf("Room %d is not occupied!\n", roomNumber);
    } else {
        hotel->rooms[roomNumber - 1].isOccupied = 0;
        printf("Room %d checked out successfully.\n", roomNumber);
    }
}

void displayRooms(Hotel *hotel) {
    printf("\nRoom Status:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        if (hotel->rooms[i].isOccupied) {
            printf("Room %d: Occupied by %s\n", hotel->rooms[i].roomNumber, hotel->rooms[i].guestName);
        } else {
            printf("Room %d: Available\n", hotel->rooms[i].roomNumber);
        }
    }
}

void displayMenu() {
    printf("\nHotel Management System\n");
    printf("1. Add Room\n");
    printf("2. Book Room\n");
    printf("3. Checkout Room\n");
    printf("4. Display Rooms\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

int main() {
    Hotel hotel;
    initializeHotel(&hotel);
    
    int choice;
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addRoom(&hotel);
                break;
            case 2:
                bookRoom(&hotel);
                break;
            case 3:
                checkoutRoom(&hotel);
                break;
            case 4:
                displayRooms(&hotel);
                break;
            case 5:
                printf("Exiting the system. Have a nice day!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}