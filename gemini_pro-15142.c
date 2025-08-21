//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rooms in the haunted house
#define NUM_ROOMS 10

// Define the possible events that can occur in each room
#define EVENT_NONE 0
#define EVENT_CREAKY_FLOOR 1
#define EVENT_HOWLING_WIND 2
#define EVENT_DOOR_SLAM 3
#define EVENT_GHOSTLY_MOAN 4

// Define the probability of each event occurring
#define PROB_CREAKY_FLOOR 0.2
#define PROB_HOWLING_WIND 0.3
#define PROB_DOOR_SLAM 0.2
#define PROB_GHOSTLY_MOAN 0.1

// Define the maximum number of events that can occur in a room
#define MAX_EVENTS 3

// Define the structure of a room
typedef struct room {
    int events[MAX_EVENTS];
    int num_events;
} room;

// Define the structure of the haunted house
typedef struct haunted_house {
    room rooms[NUM_ROOMS];
} haunted_house;

// Function to initialize the haunted house
void initialize_haunted_house(haunted_house *house) {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize each room
    for (int i = 0; i < NUM_ROOMS; i++) {
        // Reset the number of events in the room
        house->rooms[i].num_events = 0;

        // Generate a random number of events for the room
        int num_events = rand() % MAX_EVENTS + 1;

        // Generate the events for the room
        for (int j = 0; j < num_events; j++) {
            // Generate a random event
            int event = rand() % 5;

            // Add the event to the room
            house->rooms[i].events[j] = event;
        }
    }
}

// Function to simulate the experience of walking through the haunted house
void simulate_haunted_house(haunted_house *house) {
    // Start in the first room
    int current_room = 0;

    // Loop until the last room is reached
    while (current_room < NUM_ROOMS - 1) {
        // Get the events that occur in the current room
        room *room = &house->rooms[current_room];

        // Print the events that occur in the current room
        printf("You are in room %d.\n", current_room + 1);
        for (int i = 0; i < room->num_events; i++) {
            switch (room->events[i]) {
                case EVENT_CREAKY_FLOOR:
                    printf("You hear a creaky floor.\n");
                    break;
                case EVENT_HOWLING_WIND:
                    printf("You hear a howling wind.\n");
                    break;
                case EVENT_DOOR_SLAM:
                    printf("You hear a door slam.\n");
                    break;
                case EVENT_GHOSTLY_MOAN:
                    printf("You hear a ghostly moan.\n");
                    break;
            }
        }

        // Get the next room
        current_room++;
    }

    // Print the final message
    printf("You have reached the end of the haunted house.\n");
}

// Main function
int main() {
    // Create a haunted house
    haunted_house house;

    // Initialize the haunted house
    initialize_haunted_house(&house);

    // Simulate the experience of walking through the haunted house
    simulate_haunted_house(&house);

    return 0;
}