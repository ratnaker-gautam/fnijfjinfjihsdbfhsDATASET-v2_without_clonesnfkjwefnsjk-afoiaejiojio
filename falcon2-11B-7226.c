//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

// Structure to store hotel room data
struct hotelRoom {
    int roomNumber;
    int occupancy;
};

// Function to check if a room is available
int isRoomAvailable(struct hotelRoom *room) {
    return (room->occupancy == 0);
}

// Function to book a room
void bookRoom(struct hotelRoom *room) {
    if (isRoomAvailable(room)) {
        printf("Room %d is available\n", room->roomNumber);
        room->occupancy = 1;
        printf("Room %d booked\n", room->roomNumber);
    } else {
        printf("Room %d is not available\n", room->roomNumber);
    }
}

// Function to check out a room
void checkOutRoom(struct hotelRoom *room) {
    if (room->occupancy > 0) {
        printf("Room %d is checked out\n", room->roomNumber);
        room->occupancy = 0;
    } else {
        printf("Room %d is not checked out\n", room->roomNumber);
    }
}

// Function to display all available rooms
void displayAvailableRooms() {
    struct hotelRoom rooms[10];

    for (int i = 0; i < 10; i++) {
        rooms[i].roomNumber = i+1;
        rooms[i].occupancy = 0;
    }

    printf("Available rooms:\n");
    for (int i = 0; i < 10; i++) {
        if (isRoomAvailable(&rooms[i])) {
            printf("Room %d is available\n", rooms[i].roomNumber);
        }
    }
}

int main() {
    struct hotelRoom room1;
    struct hotelRoom room2;

    room1.roomNumber = 101;
    room2.roomNumber = 102;

    bookRoom(&room1);
    bookRoom(&room2);
    checkOutRoom(&room1);
    checkOutRoom(&room2);

    displayAvailableRooms();

    return 0;
}