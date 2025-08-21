//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the possible states of the haunted house
enum state {
    EMPTY,
    OCCUPIED,
    HAUNTED
};

// Define the possible events that can occur in the haunted house
enum event {
    ENTER,
    LEAVE,
    HAUNT
};

// Define the structure of the haunted house
struct haunted_house {
    enum state state;
    int num_occupants;
    int num_hauntings;
};

// Initialize the haunted house
void init_haunted_house(struct haunted_house *hh) {
    hh->state = EMPTY;
    hh->num_occupants = 0;
    hh->num_hauntings = 0;
}

// Simulate an event in the haunted house
void simulate_event(struct haunted_house *hh, enum event event) {
    switch (event) {
        case ENTER:
            if (hh->state == EMPTY) {
                hh->state = OCCUPIED;
                hh->num_occupants++;
            }
            break;
        case LEAVE:
            if (hh->state == OCCUPIED) {
                hh->state = EMPTY;
                hh->num_occupants--;
            }
            break;
        case HAUNT:
            if (hh->state == OCCUPIED) {
                hh->state = HAUNTED;
                hh->num_hauntings++;
            }
            break;
    }
}

// Print the current state of the haunted house
void print_haunted_house(struct haunted_house *hh) {
    printf("State: ");
    switch (hh->state) {
        case EMPTY:
            printf("EMPTY");
            break;
        case OCCUPIED:
            printf("OCCUPIED");
            break;
        case HAUNTED:
            printf("HAUNTED");
            break;
    }
    printf("\nNum occupants: %d\nNum hauntings: %d\n", hh->num_occupants, hh->num_hauntings);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the haunted house
    struct haunted_house hh;
    init_haunted_house(&hh);

    // Simulate a series of events in the haunted house
    for (int i = 0; i < 1000; i++) {
        // Choose a random event
        enum event event = rand() % 3;

        // Simulate the event
        simulate_event(&hh, event);

        // Print the current state of the haunted house
        print_haunted_house(&hh);
    }

    return 0;
}