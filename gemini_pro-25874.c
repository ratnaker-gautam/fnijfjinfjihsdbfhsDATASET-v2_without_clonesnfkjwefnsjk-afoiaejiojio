//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible states of a room.
enum room_state {
    EMPTY,
    OCCUPIED,
    HAUNTED
};

// Define the possible types of entities that can occupy a room.
enum entity_type {
    HUMAN,
    GHOST
};

// Define the structure of a room.
struct room {
    enum room_state state;
    enum entity_type entity;
};

// Define the dimensions of the haunted house.
#define NUM_ROOMS 10
#define NUM_FLOORS 3

// Define the probability of a room being haunted.
#define HAUNTED_PROBABILITY 0.1

// Create the haunted house.
struct room haunted_house[NUM_FLOORS][NUM_ROOMS];

// Initialize the haunted house.
void initialize_haunted_house() {
    for (int i = 0; i < NUM_FLOORS; i++) {
        for (int j = 0; j < NUM_ROOMS; j++) {
            haunted_house[i][j].state = EMPTY;
            haunted_house[i][j].entity = HUMAN;
        }
    }

    // Randomly haunt some rooms.
    srand(time(NULL));
    for (int i = 0; i < NUM_FLOORS; i++) {
        for (int j = 0; j < NUM_ROOMS; j++) {
            if ((double)rand() / RAND_MAX < HAUNTED_PROBABILITY) {
                haunted_house[i][j].state = HAUNTED;
                haunted_house[i][j].entity = GHOST;
            }
        }
    }
}

// Print the haunted house.
void print_haunted_house() {
    for (int i = 0; i < NUM_FLOORS; i++) {
        for (int j = 0; j < NUM_ROOMS; j++) {
            switch (haunted_house[i][j].state) {
                case EMPTY:
                    printf("E ");
                    break;
                case OCCUPIED:
                    printf("O ");
                    break;
                case HAUNTED:
                    printf("H ");
                    break;
            }
        }
        printf("\n");
    }
}

// Simulate a person walking through the haunted house.
void simulate_person_walking_through_haunted_house() {
    // Create a person.
    struct person {
        int floor;
        int room;
    } person;

    // Start the person on the first floor in the first room.
    person.floor = 0;
    person.room = 0;

    // Keep walking until the person reaches the last room on the last floor.
    while (person.floor < NUM_FLOORS - 1 || person.room < NUM_ROOMS - 1) {
        // Move the person to the next room.
        person.room++;

        // If the person has reached the end of the floor, move to the next floor.
        if (person.room == NUM_ROOMS) {
            person.room = 0;
            person.floor++;
        }

        // Check if the room is haunted.
        if (haunted_house[person.floor][person.room].state == HAUNTED) {
            // The person has been scared!
            printf("You have been scared by a ghost!\n");

            // End the simulation.
            break;
        }
    }

    // The person has reached the last room on the last floor.
    printf("You have escaped the haunted house!\n");
}

int main() {
    // Initialize the haunted house.
    initialize_haunted_house();

    // Print the haunted house.
    print_haunted_house();

    // Simulate a person walking through the haunted house.
    simulate_person_walking_through_haunted_house();

    return 0;
}