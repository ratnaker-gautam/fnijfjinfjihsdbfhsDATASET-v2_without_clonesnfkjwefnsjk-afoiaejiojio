//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_ROOMS 100

// Struct for hotel room
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int capacity;
    int price;
} Room;

// Struct for hotel guest
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int room_id;
    int num_rooms;
    int num_nights;
} Guest;

// Function to print hotel room information
void print_room_info(Room room) {
    printf("Room ID: %d\n", room.id);
    printf("Room Name: %s\n", room.name);
    printf("Capacity: %d\n", room.capacity);
    printf("Price: %d\n", room.price);
}

// Function to print hotel guest information
void print_guest_info(Guest guest) {
    printf("Guest ID: %d\n", guest.id);
    printf("Guest Name: %s\n", guest.name);
    printf("Room ID: %d\n", guest.room_id);
    printf("Number of Rooms: %d\n", guest.num_rooms);
    printf("Number of Nights: %d\n", guest.num_nights);
}

int main() {
    // Initialize hotel room array
    Room rooms[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].id = i + 1;
        strcpy(rooms[i].name, "Room");
        rooms[i].capacity = 2;
        rooms[i].price = 100;
    }

    // Initialize hotel guest array
    Guest guests[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; i++) {
        guests[i].id = i + 1;
        strcpy(guests[i].name, "Guest");
        guests[i].room_id = 0;
        guests[i].num_rooms = 1;
        guests[i].num_nights = 1;
    }

    // Print hotel room information
    for (int i = 0; i < MAX_ROOMS; i++) {
        print_room_info(rooms[i]);
    }

    // Print hotel guest information
    for (int i = 0; i < MAX_ROOMS; i++) {
        print_guest_info(guests[i]);
    }

    return 0;
}