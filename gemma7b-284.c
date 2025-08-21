//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: protected
#include <stdio.h>
#include <string.h>

// Define the number of rooms in the hotel
#define NUM_ROOMS 100

// Define the room structure
typedef struct Room {
    int room_no;
    char status;
    char guest_name[50];
    int num_guests;
    float room_rate;
} Room;

// Create an array of rooms
Room rooms[NUM_ROOMS];

// Function to get the room number for a given guest name
int get_room_no(char *guest_name) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (strcmp(rooms[i].guest_name, guest_name) == 0) {
            return rooms[i].room_no;
        }
    }

    return -1;
}

// Function to check if a room is available
int is_room_available(int room_no) {
    return rooms[room_no].status == 'A';
}

// Function to book a room
void book_room(char *guest_name, int num_guests, float room_rate) {
    // Find an available room
    int room_no = -1;
    for (int i = 0; i < NUM_ROOMS; i++) {
        if (is_room_available(rooms[i].room_no)) {
            room_no = rooms[i].room_no;
            break;
        }
    }

    // If no available room, return an error
    if (room_no == -1) {
        return;
    }

    // Book the room
    rooms[room_no].status = 'B';
    strcpy(rooms[room_no].guest_name, guest_name);
    rooms[room_no].num_guests = num_guests;
    rooms[room_no].room_rate = room_rate;
}

int main() {
    // Book a room
    book_room("John Doe", 2, 50.0);

    // Get the room number for a given guest name
    int room_no = get_room_no("John Doe");

    // Print the room number
    printf("Room number: %d", room_no);

    return 0;
}