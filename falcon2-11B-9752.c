//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

typedef struct hotel_room {
    int room_number;
    char room_type[10];
    int price;
    int occupancy;
} hotel_room;

typedef struct hotel_info {
    char hotel_name[50];
    char address[100];
    hotel_room rooms[10];
} hotel_info;

int main() {
    hotel_info hotel;

    // Initialize hotel information
    strcpy(hotel.hotel_name, "The Irregular Hotel");
    strcpy(hotel.address, "123 Main Street");

    int i;
    for (i = 0; i < 10; i++) {
        hotel.rooms[i].room_number = i + 1;
        strcpy(hotel.rooms[i].room_type, "Regular Room");
        hotel.rooms[i].price = 100;
        hotel.rooms[i].occupancy = 0;
    }

    // Print hotel information
    printf("Hotel Name: %s\n", hotel.hotel_name);
    printf("Address: %s\n", hotel.address);

    printf("Rooms:\n");
    for (i = 0; i < 10; i++) {
        printf("Room %d:\n", hotel.rooms[i].room_number);
        printf("Type: %s\n", hotel.rooms[i].room_type);
        printf("Price: %d\n", hotel.rooms[i].price);
        printf("Occupancy: %d\n", hotel.rooms[i].occupancy);
    }

    // Check for available rooms
    printf("Available Rooms:\n");
    for (i = 0; i < 10; i++) {
        if (hotel.rooms[i].occupancy == 0) {
            printf("Room %d:\n", hotel.rooms[i].room_number);
            printf("Type: %s\n", hotel.rooms[i].room_type);
            printf("Price: %d\n", hotel.rooms[i].price);
        }
    }

    // Allocate room
    printf("Allocating Room...\n");
    int room_number = 5; // Randomly select a room number
    hotel.rooms[room_number - 1].occupancy = 1;
    printf("Room %d allocated successfully!\n", hotel.rooms[room_number - 1].room_number);

    // Check for available rooms
    printf("Available Rooms:\n");
    for (i = 0; i < 10; i++) {
        if (hotel.rooms[i].occupancy == 0) {
            printf("Room %d:\n", hotel.rooms[i].room_number);
            printf("Type: %s\n", hotel.rooms[i].room_type);
            printf("Price: %d\n", hotel.rooms[i].price);
        }
    }

    // Check out from room
    printf("Checking out from Room %d...\n", hotel.rooms[room_number - 1].room_number);
    hotel.rooms[room_number - 1].occupancy = 0;
    printf("Room %d checked out successfully!\n", hotel.rooms[room_number - 1].room_number);

    // Print updated hotel information
    printf("Hotel Name: %s\n", hotel.hotel_name);
    printf("Address: %s\n", hotel.address);

    printf("Rooms:\n");
    for (i = 0; i < 10; i++) {
        printf("Room %d:\n", hotel.rooms[i].room_number);
        printf("Type: %s\n", hotel.rooms[i].room_type);
        printf("Price: %d\n", hotel.rooms[i].price);
        printf("Occupancy: %d\n", hotel.rooms[i].occupancy);
    }

    return 0;
}