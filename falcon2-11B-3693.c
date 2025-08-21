//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a room
typedef struct Room {
    int roomNumber;
    int bedCount;
    char roomType[20];
    int roomRate;
    int occupied;
} Room;

// Function to display room details
void displayRoom(Room *room) {
    printf("Room Number: %d\n", room->roomNumber);
    printf("Bed Count: %d\n", room->bedCount);
    printf("Room Type: %s\n", room->roomType);
    printf("Room Rate: $%.2f\n", room->roomRate);
    printf("Occupied: %d\n", room->occupied);
}

// Function to check if room is available
int isRoomAvailable(Room *room) {
    if (room->occupied == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to book a room
void bookRoom(Room *room) {
    if (isRoomAvailable(room)) {
        room->occupied = 1;
        printf("Room booked successfully!\n");
    } else {
        printf("Sorry, this room is already occupied.\n");
    }
}

// Function to check out a room
void checkOutRoom(Room *room) {
    if (isRoomAvailable(room)) {
        room->occupied = 0;
        printf("Room checked out successfully!\n");
    } else {
        printf("Sorry, this room is already occupied.\n");
    }
}

int main() {
    Room room1;
    Room room2;
    room1.roomNumber = 101;
    room1.bedCount = 2;
    strcpy(room1.roomType, "Double");
    room1.roomRate = 100.00;
    room1.occupied = 0;
    room2.roomNumber = 102;
    room2.bedCount = 1;
    strcpy(room2.roomType, "Single");
    room2.roomRate = 75.00;
    room2.occupied = 1;

    printf("Room 1 details:\n");
    displayRoom(&room1);

    printf("Room 2 details:\n");
    displayRoom(&room2);

    printf("Booking room 1:\n");
    bookRoom(&room1);

    printf("Booking room 2:\n");
    bookRoom(&room2);

    printf("Checking out room 1:\n");
    checkOutRoom(&room1);

    printf("Checking out room 2:\n");
    checkOutRoom(&room2);

    return 0;
}