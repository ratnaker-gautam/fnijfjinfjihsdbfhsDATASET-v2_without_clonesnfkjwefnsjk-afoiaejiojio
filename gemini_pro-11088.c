//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of rooms in the haunted house
#define MAX_ROOMS 10

// Define the possible states of a room
#define ROOM_EMPTY 0
#define ROOM_OCCUPIED 1
#define ROOM_SPOOKY 2

// Define the possible events that can occur in a room
#define EVENT_NONE 0
#define EVENT_CREAK 1
#define EVENT_HOWL 2
#define EVENT_SCREAM 3

// Define the structure of a room
typedef struct {
    int state;
    int event;
} Room;

// Define the structure of the haunted house
typedef struct {
    Room rooms[MAX_ROOMS];
    int num_rooms;
} HauntedHouse;

// Initialize the haunted house
void init_haunted_house(HauntedHouse *house) {
    // Set the number of rooms in the house
    house->num_rooms = MAX_ROOMS;

    // Initialize each room to be empty and have no events
    for (int i = 0; i < house->num_rooms; i++) {
        house->rooms[i].state = ROOM_EMPTY;
        house->rooms[i].event = EVENT_NONE;
    }
}

// Generate a random event for a room
int generate_event() {
    // Generate a random number between 0 and 3
    int random_number = rand() % 4;

    // Return the corresponding event
    switch (random_number) {
        case 0:
            return EVENT_NONE;
        case 1:
            return EVENT_CREAK;
        case 2:
            return EVENT_HOWL;
        case 3:
            return EVENT_SCREAM;
    }
}

// Update the state of a room
void update_room(Room *room) {
    // If the room is empty, there is a 10% chance that it will become occupied
    if (room->state == ROOM_EMPTY) {
        if (rand() % 10 == 0) {
            room->state = ROOM_OCCUPIED;
        }
    }

    // If the room is occupied, there is a 50% chance that it will become spooky
    else if (room->state == ROOM_OCCUPIED) {
        if (rand() % 2 == 0) {
            room->state = ROOM_SPOOKY;
        }
    }

    // If the room is spooky, there is a 25% chance that it will have an event
    else if (room->state == ROOM_SPOOKY) {
        if (rand() % 4 == 0) {
            room->event = generate_event();
        }
    }
}

// Print the state of the haunted house
void print_haunted_house(HauntedHouse *house) {
    // Print the header
    printf("Room | State | Event\n");
    printf("------|-------|-------\n");

    // Print each room
    for (int i = 0; i < house->num_rooms; i++) {
        printf(" %d   | ", i + 1);

        // Print the state of the room
        switch (house->rooms[i].state) {
            case ROOM_EMPTY:
                printf("Empty");
                break;
            case ROOM_OCCUPIED:
                printf("Occupied");
                break;
            case ROOM_SPOOKY:
                printf("Spooky");
                break;
        }

        // Print the event in the room
        printf(" | ");
        switch (house->rooms[i].event) {
            case EVENT_NONE:
                printf("None");
                break;
            case EVENT_CREAK:
                printf("Creak");
                break;
            case EVENT_HOWL:
                printf("Howl");
                break;
            case EVENT_SCREAM:
                printf("Scream");
                break;
        }

        // Print a newline
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a haunted house
    HauntedHouse house;
    init_haunted_house(&house);

    // Update the state of the haunted house 10 times
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < house.num_rooms; j++) {
            update_room(&house.rooms[j]);
        }
    }

    // Print the state of the haunted house
    print_haunted_house(&house);

    return 0;
}