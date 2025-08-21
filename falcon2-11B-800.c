//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold room information
typedef struct {
    int roomNumber;
    char name[50];
    int price;
} Room;

// Define a structure to hold hotel information
typedef struct {
    int hotelNumber;
    char name[50];
    int capacity;
    Room rooms[50];
} Hotel;

// Function to add a room to the hotel
void addRoom(Hotel* hotel, int roomNumber, char* name, int price) {
    hotel->rooms[roomNumber].roomNumber = roomNumber;
    strcpy(hotel->rooms[roomNumber].name, name);
    hotel->rooms[roomNumber].price = price;
}

// Function to print hotel information
void printHotel(Hotel* hotel) {
    printf("Hotel %d\n", hotel->hotelNumber);
    printf("Name: %s\n", hotel->name);
    printf("Capacity: %d\n", hotel->capacity);
    printf("Rooms:\n");
    for (int i = 0; i < hotel->capacity; i++) {
        printf("Room %d: %s - %d\n", i + 1, hotel->rooms[i].name, hotel->rooms[i].price);
    }
}

// Function to check availability of a room
int isRoomAvailable(Hotel* hotel, int roomNumber) {
    if (roomNumber > hotel->capacity || roomNumber < 1) {
        printf("Invalid room number\n");
        return 0;
    }
    return 1;
}

// Function to check availability of all rooms
int isHotelFull(Hotel* hotel) {
    for (int i = 0; i < hotel->capacity; i++) {
        if (!isRoomAvailable(hotel, i + 1)) {
            return 0;
        }
    }
    return 1;
}

// Function to book a room
void bookRoom(Hotel* hotel, int roomNumber) {
    if (!isRoomAvailable(hotel, roomNumber)) {
        printf("Room not available\n");
        return;
    }
    printf("Room %d booked\n", roomNumber);
}

// Function to check out a room
void checkOutRoom(Hotel* hotel, int roomNumber) {
    if (!isRoomAvailable(hotel, roomNumber)) {
        printf("Room not available\n");
        return;
    }
    printf("Room %d checked out\n", roomNumber);
}

// Main function
int main() {
    // Create a hotel
    Hotel hotel;
    hotel.hotelNumber = 123;
    strcpy(hotel.name, "C Hotel");
    hotel.capacity = 10;

    // Add rooms to the hotel
    addRoom(&hotel, 1, "Room 1", 100);
    addRoom(&hotel, 2, "Room 2", 150);
    addRoom(&hotel, 3, "Room 3", 200);
    addRoom(&hotel, 4, "Room 4", 250);
    addRoom(&hotel, 5, "Room 5", 300);
    addRoom(&hotel, 6, "Room 6", 350);
    addRoom(&hotel, 7, "Room 7", 400);
    addRoom(&hotel, 8, "Room 8", 450);
    addRoom(&hotel, 9, "Room 9", 500);
    addRoom(&hotel, 10, "Room 10", 550);

    // Print hotel information
    printf("Hotel Information:\n");
    printHotel(&hotel);

    // Check availability of room 1
    int roomNumber = 1;
    if (isRoomAvailable(&hotel, roomNumber)) {
        printf("Room %d is available\n", roomNumber);
    } else {
        printf("Room %d is not available\n", roomNumber);
    }

    // Check availability of all rooms
    if (isHotelFull(&hotel)) {
        printf("Hotel is full\n");
    }

    // Book room 2
    bookRoom(&hotel, 2);

    // Check availability of room 2
    roomNumber = 2;
    if (isRoomAvailable(&hotel, roomNumber)) {
        printf("Room %d is available\n", roomNumber);
    } else {
        printf("Room %d is not available\n", roomNumber);
    }

    // Check out room 5
    checkOutRoom(&hotel, 5);

    // Check availability of room 5
    roomNumber = 5;
    if (isRoomAvailable(&hotel, roomNumber)) {
        printf("Room %d is available\n", roomNumber);
    } else {
        printf("Room %d is not available\n", roomNumber);
    }

    return 0;
}