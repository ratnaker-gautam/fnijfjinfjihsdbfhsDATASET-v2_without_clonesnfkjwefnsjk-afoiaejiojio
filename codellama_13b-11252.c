//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Struct to represent the haunted house
typedef struct {
    int rooms[5]; // Array of rooms
    int current_room; // Current room
    int visited_rooms[5]; // Array of visited rooms
    int num_visited; // Number of visited rooms
    int hauntings; // Number of hauntings
} haunted_house;

// Function to initialize the haunted house
void init_haunted_house(haunted_house *house) {
    for (int i = 0; i < 5; i++) {
        house->rooms[i] = i + 1;
        house->visited_rooms[i] = 0;
    }
    house->current_room = 1;
    house->num_visited = 0;
    house->hauntings = 0;
}

// Function to check if the haunted house is haunted
int is_haunted(haunted_house *house) {
    return house->hauntings > 0;
}

// Function to move to the next room
void move_to_next_room(haunted_house *house) {
    if (house->current_room < 5) {
        house->current_room++;
    } else {
        house->current_room = 1;
    }
}

// Function to check if the current room is visited
int is_visited(haunted_house *house) {
    for (int i = 0; i < house->num_visited; i++) {
        if (house->visited_rooms[i] == house->current_room) {
            return 1;
        }
    }
    return 0;
}

// Function to visit the current room
void visit_current_room(haunted_house *house) {
    if (!is_visited(house)) {
        house->visited_rooms[house->num_visited] = house->current_room;
        house->num_visited++;
    }
}

// Function to haunt the haunted house
void haunt(haunted_house *house) {
    house->hauntings++;
}

int main() {
    // Initialize the haunted house
    haunted_house house;
    init_haunted_house(&house);

    // Loop until the haunted house is haunted
    while (!is_haunted(&house)) {
        // Move to the next room
        move_to_next_room(&house);
        // Visit the current room
        visit_current_room(&house);
        // Haunt the haunted house
        haunt(&house);
    }

    // Print the hauntings
    printf("The haunted house is haunted %d times.\n", house.hauntings);

    return 0;
}