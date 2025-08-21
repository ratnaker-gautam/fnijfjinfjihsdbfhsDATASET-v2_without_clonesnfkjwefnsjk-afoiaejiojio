//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a hotel room
typedef struct {
    int roomNumber;
    char name[50];
    int pricePerNight;
    int occupancy;
} Room;

// Define a structure to represent the hotel
typedef struct {
    Room rooms[10];
    int numRooms;
    char name[50];
    int pricePerNight;
} Hotel;

// Function to initialize a hotel with some sample data
void initHotel(Hotel *hotel) {
    strcpy(hotel->name, "ABC Hotel");
    hotel->pricePerNight = 100;
    for (int i = 0; i < 10; i++) {
        strcpy(hotel->rooms[i].name, "Room ");
        sprintf(hotel->rooms[i].name + strlen(hotel->rooms[i].name), "%d", i+1);
        hotel->rooms[i].roomNumber = i+1;
        hotel->rooms[i].pricePerNight = 50;
        hotel->rooms[i].occupancy = 0;
    }
    hotel->numRooms = 10;
}

// Function to print the details of a hotel room
void printRoom(Room *room) {
    printf("Room %d: %s\n", room->roomNumber, room->name);
    printf("Price per night: $%.2f\n", room->pricePerNight);
    printf("Occupancy: %d\n", room->occupancy);
}

// Function to check if a room is available
int isAvailable(Room *room) {
    return (room->occupancy == 0);
}

// Function to book a room
void bookRoom(Room *room) {
    if (isAvailable(room)) {
        room->occupancy++;
        printf("Room %d booked.\n", room->roomNumber);
    } else {
        printf("Room %d is not available.\n", room->roomNumber);
    }
}

// Function to check out a room
void checkOutRoom(Room *room) {
    if (room->occupancy > 0) {
        room->occupancy--;
        printf("Room %d checked out.\n", room->roomNumber);
    } else {
        printf("Room %d is not available.\n", room->roomNumber);
    }
}

// Function to print the details of a hotel
void printHotelDetails(Hotel *hotel) {
    printf("Hotel: %s\n", hotel->name);
    printf("Price per night: $%.2f\n", hotel->pricePerNight);
    printf("Number of rooms: %d\n", hotel->numRooms);
}

// Main program
int main() {
    Hotel hotel;
    initHotel(&hotel);

    printf("Room 1 details:\n");
    printRoom(&hotel.rooms[0]);

    printf("Room 2 details:\n");
    printRoom(&hotel.rooms[1]);

    printf("Room 3 details:\n");
    printRoom(&hotel.rooms[2]);

    printf("Room 4 details:\n");
    printRoom(&hotel.rooms[3]);

    printf("Room 5 details:\n");
    printRoom(&hotel.rooms[4]);

    printf("Room 6 details:\n");
    printRoom(&hotel.rooms[5]);

    printf("Room 7 details:\n");
    printRoom(&hotel.rooms[6]);

    printf("Room 8 details:\n");
    printRoom(&hotel.rooms[7]);

    printf("Room 9 details:\n");
    printRoom(&hotel.rooms[8]);

    printf("Room 10 details:\n");
    printRoom(&hotel.rooms[9]);

    printf("\nBooking Room 1:\n");
    bookRoom(&hotel.rooms[0]);

    printf("\nBooking Room 2:\n");
    bookRoom(&hotel.rooms[1]);

    printf("\nBooking Room 3:\n");
    bookRoom(&hotel.rooms[2]);

    printf("\nBooking Room 4:\n");
    bookRoom(&hotel.rooms[3]);

    printf("\nBooking Room 5:\n");
    bookRoom(&hotel.rooms[4]);

    printf("\nBooking Room 6:\n");
    bookRoom(&hotel.rooms[5]);

    printf("\nBooking Room 7:\n");
    bookRoom(&hotel.rooms[6]);

    printf("\nBooking Room 8:\n");
    bookRoom(&hotel.rooms[7]);

    printf("\nBooking Room 9:\n");
    bookRoom(&hotel.rooms[8]);

    printf("\nBooking Room 10:\n");
    bookRoom(&hotel.rooms[9]);

    printf("\nChecking out Room 1:\n");
    checkOutRoom(&hotel.rooms[0]);

    printf("\nChecking out Room 2:\n");
    checkOutRoom(&hotel.rooms[1]);

    printf("\nChecking out Room 3:\n");
    checkOutRoom(&hotel.rooms[2]);

    printf("\nChecking out Room 4:\n");
    checkOutRoom(&hotel.rooms[3]);

    printf("\nChecking out Room 5:\n");
    checkOutRoom(&hotel.rooms[4]);

    printf("\nChecking out Room 6:\n");
    checkOutRoom(&hotel.rooms[5]);

    printf("\nChecking out Room 7:\n");
    checkOutRoom(&hotel.rooms[6]);

    printf("\nChecking out Room 8:\n");
    checkOutRoom(&hotel.rooms[7]);

    printf("\nChecking out Room 9:\n");
    checkOutRoom(&hotel.rooms[8]);

    printf("\nChecking out Room 10:\n");
    checkOutRoom(&hotel.rooms[9]);

    printHotelDetails(&hotel);

    return 0;
}