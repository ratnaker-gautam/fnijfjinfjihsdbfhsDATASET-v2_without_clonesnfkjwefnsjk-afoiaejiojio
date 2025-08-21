//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of rooms
#define MAX_ROOMS 10

// Define the structure of a room
typedef struct {
    char name[50];
    int is_haunted;
} Room;

// Function to initialize a room
void init_room(Room* room) {
    room->is_haunted = rand() % 2; // Randomly set the room to be haunted or not
    sprintf(room->name, "Room %d", rand() % MAX_ROOMS + 1); // Randomly generate a name for the room
}

// Function to check if a room is haunted
int is_room_haunted(Room* room) {
    return room->is_haunted;
}

// Function to print the details of a room
void print_room_details(Room* room) {
    printf("Name: %s\n", room->name);
    if (is_room_haunted(room)) {
        printf("This room is haunted!\n");
    } else {
        printf("This room is not haunted.\n");
    }
}

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create an array of rooms
    Room rooms[MAX_ROOMS];

    // Initialize each room
    for (int i = 0; i < MAX_ROOMS; i++) {
        init_room(&rooms[i]);
    }

    // Print the details of each room
    printf("Welcome to the haunted house!\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        print_room_details(&rooms[i]);
    }

    return 0;
}