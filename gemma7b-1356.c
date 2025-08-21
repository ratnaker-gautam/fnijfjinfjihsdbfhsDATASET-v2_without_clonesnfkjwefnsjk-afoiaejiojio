//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store room information
typedef struct Room {
    int room_no;
    char status;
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

// Define a function to get the room number of a booked room
int get_room_number(Room *room) {
    return room->room_no;
}

// Create an array of rooms
Room rooms[10] = {
    {1, 'A', 0},
    {2, 'A', 0},
    {3, 'A', 0},
    {4, 'A', 0},
    {5, 'A', 0},
    {6, 'A', 0},
    {7, 'A', 0},
    {8, 'A', 0},
    {9, 'A', 0},
    {10, 'A', 0}
};

// Main function
int main() {
    // Book a room
    book_room(&rooms[0]);

    // Get the room number of the booked room
    int room_number = get_room_number(&rooms[0]);

    // Print the room number
    printf("Your room number is: %d", room_number);

    return 0;
}