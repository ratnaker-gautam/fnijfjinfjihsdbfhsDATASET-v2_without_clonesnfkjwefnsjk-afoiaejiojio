//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

// Define a structure to store hotel room information
struct room_info {
    int room_no;
    char room_type;
    int available;
    float rate;
};

// Create an array of structure elements
struct room_info rooms[100];

// Function to search for a room
int search_room(int room_no) {
    for (int i = 0; i < 100; i++) {
        if (rooms[i].room_no == room_no) {
            return i;
        }
    }
    return -1;
}

// Function to book a room
void book_room(int room_no, char room_type, int available, float rate) {
    int index = search_room(room_no);
    if (index != -1) {
        rooms[index].available = 0;
        rooms[index].room_type = room_type;
        rooms[index].rate = rate;
    }
}

// Function to display room information
void display_room(int room_no) {
    int index = search_room(room_no);
    if (index != -1) {
        printf("Room No: %d\n", rooms[index].room_no);
        printf("Room Type: %c\n", rooms[index].room_type);
        printf("Available: %d\n", rooms[index].available);
        printf("Rate: %.2f\n", rooms[index].rate);
    }
}

int main() {
    // Initialize the rooms array
    for (int i = 0; i < 100; i++) {
        rooms[i].available = 1;
    }

    // Book a room
    book_room(101, 'A', 0, 500.0);
    book_room(102, 'B', 1, 600.0);

    // Display room information
    display_room(101);
    display_room(102);

    return 0;
}