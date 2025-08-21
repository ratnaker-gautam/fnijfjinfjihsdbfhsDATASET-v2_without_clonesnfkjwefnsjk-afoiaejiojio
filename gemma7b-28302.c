//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Define a structure for a hotel room
typedef struct Room
{
    int number;
    char status;
    int guests;
} Room;

// Define a function to check if a room is available
int is_room_available(Room *room)
{
    return room->status == 'A' && room->guests == 0;
}

// Define a function to check if a room is occupied
int is_room_occupied(Room *room)
{
    return room->status == 'O' && room->guests > 0;
}

// Define a function to assign a room to a guest
void assign_room(Room *room, int guests)
{
    room->status = 'O';
    room->guests = guests;
}

// Define a function to check if a guest is in a room
int is_guest_in_room(Room *room, int guest_id)
{
    return room->guests == guest_id;
}

// Define a function to check if a guest has checked out
int has_guest_checked_out(Room *room, int guest_id)
{
    return room->guests == 0 && room->status == 'A';
}

// Create an array of rooms
Room rooms[10];

// Initialize the rooms
void initialize_rooms()
{
    for (int i = 0; i < 10; i++)
    {
        rooms[i].number = i + 1;
        rooms[i].status = 'A';
        rooms[i].guests = 0;
    }
}

// Main function
int main()
{
    initialize_rooms();

    // Check if room 5 is available
    if (is_room_available(&rooms[4]))
    {
        // Assign room 5 to a guest
        assign_room(&rooms[4], 2);
    }

    // Check if guest 1 is in room 3
    if (is_guest_in_room(&rooms[2], 1))
    {
        // Guest 1 has checked out
        has_guest_checked_out(&rooms[2], 1);
    }

    // Print the status of room 2
    printf("Room status: %c", rooms[1].status);

    return 0;
}