//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Define the number of rooms
#define NUM_ROOMS 10

// Define the room structure
typedef struct Room {
    int room_no;
    char status;
    struct Guest {
        char name[50];
        int num_persons;
    } guest;
} Room;

// Create an array of rooms
Room rooms[NUM_ROOMS];

// Function to check if a room is available
int is_room_available(int room_no) {
    return rooms[room_no].status == 'A';
}

// Function to book a room
void book_room(int room_no, char *guest_name, int num_persons) {
    rooms[room_no].status = 'B';
    strcpy(rooms[room_no].guest.name, guest_name);
    rooms[room_no].guest.num_persons = num_persons;
}

// Function to get the guest name from a room
char *get_guest_name(int room_no) {
    return rooms[room_no].guest.name;
}

// Function to get the number of persons in a room
int get_num_persons(int room_no) {
    return rooms[room_no].guest.num_persons;
}

int main() {
    // Initialize the rooms
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].room_no = i + 1;
        rooms[i].status = 'A';
    }

    // Book a room
    book_room(2, "John Doe", 2);

    // Get the guest name from a room
    printf("Guest name: %s", get_guest_name(2));

    // Get the number of persons in a room
    printf("Number of persons: %d", get_num_persons(2));

    return 0;
}