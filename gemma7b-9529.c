//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <string.h>

// Define a structure for a hotel room
typedef struct Room {
    int room_number;
    char status;
    char type;
    int occupancy;
    float rate;
} Room;

// Define a function to check if a room is available
int is_room_available(Room *room) {
    return room->status == 'A' && room->occupancy == 0;
}

// Define a function to check if a room type is available
int is_room_type_available(Room *room, char type) {
    return room->type == type && is_room_available(room);
}

// Define a function to book a room
void book_room(Room *room) {
    room->occupancy = 1;
    room->status = 'O';
}

// Define a function to get the rate of a room
float get_room_rate(Room *room) {
    return room->rate;
}

// Main function
int main() {
    // Create an array of rooms
    Room rooms[] = {
        {101, 'A', 'D', 0, 50.0},
        {102, 'A', 'S', 0, 60.0},
        {103, 'O', 'D', 1, 50.0},
        {104, 'A', 'S', 0, 60.0},
        {105, 'A', 'T', 0, 70.0}
    };

    // Check if room 102 is available
    if (is_room_available(&rooms[1])) {
        // Book room 102
        book_room(&rooms[1]);

        // Get the rate of room 102
        float rate = get_room_rate(&rooms[1]);

        // Print the rate
        printf("The rate of room 102 is $%.2f.", rate);
    } else {
        // Print an error message
        printf("Room 102 is not available.");
    }

    return 0;
}