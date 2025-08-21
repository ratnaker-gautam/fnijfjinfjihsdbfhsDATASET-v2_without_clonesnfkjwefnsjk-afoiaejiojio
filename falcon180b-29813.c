//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of rooms in the haunted house
#define MAX_ROOMS 10

// Define the structure for a room in the haunted house
typedef struct {
    char* name;
    int is_haunted;
} Room;

// Function to initialize a room with a name and whether it's haunted or not
void init_room(Room* room, char* name, int is_haunted) {
    room->name = name;
    room->is_haunted = is_haunted;
}

// Function to print the details of a room
void print_room(Room* room) {
    printf("Room Name: %s\n", room->name);
    if (room->is_haunted) {
        printf("This room is haunted!\n");
    } else {
        printf("This room is not haunted.\n");
    }
}

// Function to generate a random number between min and max (inclusive)
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random haunted house with a given number of rooms
void generate_haunted_house(int num_rooms) {
    // Initialize the rooms
    Room rooms[MAX_ROOMS];
    for (int i = 0; i < num_rooms; i++) {
        init_room(&rooms[i], "Room ", rand_range(0, 1));
    }

    // Print the details of each room
    printf("Haunted House:\n");
    for (int i = 0; i < num_rooms; i++) {
        print_room(&rooms[i]);
    }
}

int main() {
    srand(time(NULL));

    // Generate a haunted house with a random number of rooms between 5 and 10
    int num_rooms = rand_range(5, 10);
    printf("Generating a haunted house with %d rooms...\n", num_rooms);
    generate_haunted_house(num_rooms);

    return 0;
}