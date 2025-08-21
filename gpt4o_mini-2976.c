//GPT-4o-mini DATASET v1.0 Category: Hotel Management System ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define NAME_LEN 50
#define ADDRESS_LEN 100

typedef enum { SINGLE, DOUBLE, SUITE } RoomType;

typedef struct {
    int roomNumber;
    RoomType type;
    int isOccupied;
    char guestName[NAME_LEN];
    char guestAddress[ADDRESS_LEN];
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int totalRooms;
} Hotel;

void initializeHotel(Hotel *hotel, int totalRooms) {
    hotel->totalRooms = totalRooms;
    for (int i = 0; i < totalRooms; i++) {
        hotel->rooms[i].roomNumber = i + 1;
        hotel->rooms[i].type = (i % 3 == 0) ? SINGLE : (i % 3 == 1) ? DOUBLE : SUITE;
        hotel->rooms[i].isOccupied = 0;
        strcpy(hotel->rooms[i].guestName, "");
        strcpy(hotel->rooms[i].guestAddress, "");
    }
}

void displayRooms(Hotel *hotel) {
    printf("\nRoom Information:\n");
    for (int i = 0; i < hotel->totalRooms; i++) {
        printf("Room Number: %d | Type: %s | Status: %s\n",
               hotel->rooms[i].roomNumber,
               hotel->rooms[i].type == SINGLE ? "Single" : 
               hotel->rooms[i].type == DOUBLE ? "Double" : "Suite",
               hotel->rooms[i].isOccupied ? "Occupied" : "Available");
    }
    printf("\n");
}

void checkIn(Hotel *hotel, int roomNumber) {
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number.\n");
        return;
    }

    Room *room = &hotel->rooms[roomNumber - 1];
    if (room->isOccupied) {
        printf("Room %d is already occupied.\n", roomNumber);
        return;
    }

    printf("Enter guest name: ");
    fgets(room->guestName, NAME_LEN, stdin);
    room->guestName[strcspn(room->guestName, "\n")] = 0; // Remove trailing newline

    printf("Enter guest address: ");
    fgets(room->guestAddress, ADDRESS_LEN, stdin);
    room->guestAddress[strcspn(room->guestAddress, "\n")] = 0; // Remove trailing newline

    room->isOccupied = 1;
    printf("Check-in successful for %s in room %d.\n", room->guestName, roomNumber);
}

void checkOut(Hotel *hotel, int roomNumber) {
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number.\n");
        return;
    }

    Room *room = &hotel->rooms[roomNumber - 1];
    if (!room->isOccupied) {
        printf("Room %d is already vacant.\n", roomNumber);
        return;
    }

    printf("Checking out %s from room %d.\n", room->guestName, roomNumber);
    room->isOccupied = 0;
    strcpy(room->guestName, "");
    strcpy(room->guestAddress, "");
}

void searchRoom(Hotel *hotel, int roomNumber) {
    if (roomNumber < 1 || roomNumber > hotel->totalRooms) {
        printf("Invalid room number.\n");
        return;
    }

    Room *room = &hotel->rooms[roomNumber - 1];
    if (room->isOccupied) {
        printf("Room %d is occupied by %s. Address: %s\n",
               roomNumber, room->guestName, room->guestAddress);
    } else {
        printf("Room %d is available for booking.\n", roomNumber);
    }
}

int main() {
    Hotel myHotel;
    int choice, roomNumber;

    initializeHotel(&myHotel, MAX_ROOMS);

    do {
        printf("\nWelcome to the Hotel Management System\n");
        printf("1. Display Rooms\n");
        printf("2. Check-In\n");
        printf("3. Check-Out\n");
        printf("4. Search Room\n");
        printf("5. Exit\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);
        getchar(); // Eat up the newline

        switch (choice) {
            case 1:
                displayRooms(&myHotel);
                break;
            case 2:
                printf("Enter room number to check-in: ");
                scanf("%d", &roomNumber);
                getchar(); // Eat up the newline
                checkIn(&myHotel, roomNumber);
                break;
            case 3:
                printf("Enter room number to check-out: ");
                scanf("%d", &roomNumber);
                getchar(); // Eat up the newline
                checkOut(&myHotel, roomNumber);
                break;
            case 4:
                printf("Enter room number to search: ");
                scanf("%d", &roomNumber);
                getchar(); // Eat up the newline
                searchRoom(&myHotel, roomNumber);
                break;
            case 5:
                printf("Exiting the Hotel Management System. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}