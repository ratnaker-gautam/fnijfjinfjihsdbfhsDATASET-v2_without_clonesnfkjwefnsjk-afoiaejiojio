//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to store hotel room information
typedef struct Room {
    int number;
    char status;
    char type;
    int occupancy;
} Room;

// Define a function to check if a room is available
int is_room_available(Room *room) {
    return room->status == 'A' && room->occupancy == 0;
}

// Define a function to book a room
void book_room(Room *room) {
    room->status = 'B';
    room->occupancy = 1;
}

// Define a function to list available rooms
void list_available_rooms(Room *rooms) {
    for (int i = 0; i < 10; i++) {
        if (is_room_available(&rooms[i])) {
            printf("Room number: %d, Type: %c, Occupancy: %d\n", rooms[i].number, rooms[i].type, rooms[i].occupancy);
        }
    }
}

int main() {
    // Create an array of rooms
    Room rooms[10] = {
        {1, 'A', 'D', 0},
        {2, 'A', 'F', 0},
        {3, 'A', 'C', 0},
        {4, 'B', 'D', 1},
        {5, 'A', 'F', 0},
        {6, 'A', 'C', 0},
        {7, 'A', 'D', 0},
        {8, 'A', 'F', 0},
        {9, 'A', 'C', 0},
        {10, 'A', 'D', 0}
    };

    // List available rooms
    list_available_rooms(rooms);

    // Book a room
    book_room(&rooms[2]);

    // List available rooms after booking a room
    list_available_rooms(rooms);

    return 0;
}