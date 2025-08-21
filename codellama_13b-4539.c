//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: recursive
/*
* hotel_management_system.c
*
* A recursive hotel management system program in C.
*/

#include <stdio.h>
#include <stdlib.h>

// Function to check if a room is available
int is_room_available(int room_number, int* rooms)
{
    if (room_number == 0)
    {
        return 1;
    }
    else if (rooms[room_number] == 1)
    {
        return 0;
    }
    else
    {
        return is_room_available(room_number - 1, rooms);
    }
}

// Function to book a room
void book_room(int room_number, int* rooms)
{
    if (is_room_available(room_number, rooms))
    {
        rooms[room_number] = 1;
    }
}

// Function to display the available rooms
void display_available_rooms(int* rooms, int num_rooms)
{
    for (int i = 0; i < num_rooms; i++)
    {
        if (rooms[i] == 0)
        {
            printf("Room %d is available\n", i + 1);
        }
    }
}

// Function to display the booked rooms
void display_booked_rooms(int* rooms, int num_rooms)
{
    for (int i = 0; i < num_rooms; i++)
    {
        if (rooms[i] == 1)
        {
            printf("Room %d is booked\n", i + 1);
        }
    }
}

int main()
{
    int num_rooms = 5;
    int rooms[num_rooms];

    // Initialize the rooms to available
    for (int i = 0; i < num_rooms; i++)
    {
        rooms[i] = 0;
    }

    // Book a room
    book_room(3, rooms);

    // Display the available and booked rooms
    display_available_rooms(rooms, num_rooms);
    display_booked_rooms(rooms, num_rooms);

    return 0;
}