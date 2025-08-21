//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_NAME 50

struct Room {
    int roomNumber;
    char guestName[MAX_NAME];
    int isOccupied; // 1 if occupied, 0 if free
};

struct Hotel {
    struct Room rooms[MAX_ROOMS];
    int totalRooms;
};

// Function prototypes
void initializeHotel(struct Hotel* hotel);
void displayRooms(struct Hotel* hotel);
int checkIn(struct Hotel* hotel, int roomNumber, const char* guestName);
int checkOut(struct Hotel* hotel, int roomNumber);
void displayMenu();

int main() {
    struct Hotel myHotel;
    initializeHotel(&myHotel);

    int choice, roomNumber;
    char guestName[MAX_NAME];

    do {
        displayMenu();
        printf("Please enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Display rooms
                displayRooms(&myHotel);
                break;
            case 2: // Check-in
                printf("Enter room number for check-in: ");
                scanf("%d", &roomNumber);
                printf("Enter guest name: ");
                scanf("%s", guestName);
                if (checkIn(&myHotel, roomNumber, guestName)) {
                    printf("Check-in successful for %s in room %d!\n", guestName, roomNumber);
                } else {
                    printf("Error: Room %d is not available!\n", roomNumber);
                }
                break;
            case 3: // Check-out
                printf("Enter room number for check-out: ");
                scanf("%d", &roomNumber);
                if (checkOut(&myHotel, roomNumber)) {
                    printf("Check-out successful from room %d!\n", roomNumber);
                } else {
                    printf("Error: Room %d is already free!\n", roomNumber);
                }
                break;
            case 4: // Exit
                printf("Exiting the hotel management system. Stay safe!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
        printf("\n");
    } while (choice != 4);

    return 0;
}

void initializeHotel(struct Hotel* hotel) {
    hotel->totalRooms = MAX_ROOMS;
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].isOccupied = 0; // Set all rooms as free
        strcpy(hotel->rooms[i].guestName, ""); // Clear guest names
    }
}

void displayRooms(struct Hotel* hotel) {
    printf("Room Number\tGuest Name\tStatus\n");
    printf("---------------------------------------------\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        printf("%d\t\t%s\t\t%s\n", 
            hotel->rooms[i].roomNumber, 
            hotel->rooms[i].isOccupied ? hotel->rooms[i].guestName : "No Guest", 
            hotel->rooms[i].isOccupied ? "Occupied" : "Available");
    }
}

int checkIn(struct Hotel* hotel, int roomNumber, const char* guestName) {
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number!\n");
        return 0;
    }
    if (hotel->rooms[roomNumber - 1].isOccupied) {
        return 0; // Room is already occupied
    }
    hotel->rooms[roomNumber - 1].isOccupied = 1;
    strcpy(hotel->rooms[roomNumber - 1].guestName, guestName);
    return 1; // Successful check-in
}

int checkOut(struct Hotel* hotel, int roomNumber) {
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number!\n");
        return 0;
    }
    if (!hotel->rooms[roomNumber - 1].isOccupied) {
        return 0; // Room is already free
    }
    hotel->rooms[roomNumber - 1].isOccupied = 0;
    strcpy(hotel->rooms[roomNumber - 1].guestName, ""); // Clear guest name
    return 1; // Successful check-out
}

void displayMenu() {
    printf("*********** Hotel Management System ***********\n");
    printf("1. Display Rooms\n");
    printf("2. Check-in\n");
    printf("3. Check-out\n");
    printf("4. Exit\n");
}