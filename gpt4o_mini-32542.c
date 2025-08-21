//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LENGTH 50

typedef struct {
    int roomNumber;
    char guestName[NAME_LENGTH];
    int isOccupied;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int roomCount;
} Hotel;

void initializeHotel(Hotel* hotel) {
    hotel->roomCount = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].isOccupied = 0;
        strcpy(hotel->rooms[i].guestName, "");
    }
}

void displayAvailableRooms(Hotel* hotel) {
    printf("Available Rooms:\n");
    for (int i = 0; i < hotel->roomCount; i++) {
        if (!hotel->rooms[i].isOccupied) {
            printf("Room Number: %d\n", hotel->rooms[i].roomNumber);
        }
    }
}

void checkIn(Hotel* hotel, char* guestName, int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }
    
    Room* room = &hotel->rooms[roomNumber - 1];
    if (room->isOccupied) {
        printf("Room %d is already occupied!\n", room->roomNumber);
        return;
    }
    
    room->isOccupied = 1;
    strcpy(room->guestName, guestName);
    printf("Checked in %s to Room %d.\n", guestName, room->roomNumber);
}

void checkOut(Hotel* hotel, int roomNumber) {
    if (roomNumber < 1 || roomNumber > MAX_ROOMS) {
        printf("Invalid Room Number!\n");
        return;
    }
    
    Room* room = &hotel->rooms[roomNumber - 1];
    if (!room->isOccupied) {
        printf("Room %d is already vacant!\n", room->roomNumber);
        return;
    }
    
    room->isOccupied = 0;
    printf("Checked out from Room %d. Goodbye %s!\n", room->roomNumber, room->guestName);
    strcpy(room->guestName, "");
}

void displayCurrentGuests(Hotel* hotel) {
    printf("Current Guests:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (hotel->rooms[i].isOccupied) {
            printf("Room Number: %d, Guest Name: %s\n", hotel->rooms[i].roomNumber, hotel->rooms[i].guestName);
        }
    }
}

void printMenu() {
    printf("\nHotel Management System\n");
    printf("1. Check In\n");
    printf("2. Check Out\n");
    printf("3. Display Available Rooms\n");
    printf("4. Display Current Guests\n");
    printf("5. Exit\n");
}

int main() {
    Hotel hotel;
    initializeHotel(&hotel);
    
    int choice, roomNumber;
    char guestName[NAME_LENGTH];
    
    while (1) {
        printMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter Guest Name: ");
                scanf(" %[^\n]s", guestName);
                printf("Enter Room Number: ");
                scanf("%d", &roomNumber);
                checkIn(&hotel, guestName, roomNumber);
                break;
            case 2:
                printf("Enter Room Number to Check Out: ");
                scanf("%d", &roomNumber);
                checkOut(&hotel, roomNumber);
                break;
            case 3:
                displayAvailableRooms(&hotel);
                break;
            case 4:
                displayCurrentGuests(&hotel);
                break;
            case 5:
                printf("Exiting the system. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}