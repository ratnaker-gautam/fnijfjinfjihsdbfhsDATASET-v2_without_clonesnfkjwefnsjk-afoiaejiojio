//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: thoughtful
// Haunted House Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Struct for keeping track of haunted house state
typedef struct {
    int rooms[3];
    int ghosts[3];
    int visitors[3];
} HauntedHouse;

// Initialize haunted house
void init_haunted_house(HauntedHouse *house) {
    for (int i = 0; i < 3; i++) {
        house->rooms[i] = 1;
        house->ghosts[i] = 1;
        house->visitors[i] = 0;
    }
}

// Simulate haunted house visit
void visit_haunted_house(HauntedHouse *house) {
    for (int i = 0; i < 3; i++) {
        if (house->visitors[i] == 0) {
            house->visitors[i] = 1;
            return;
        }
    }
}

// Simulate haunted house encounter
void encounter_ghost(HauntedHouse *house, int room) {
    int ghost = rand() % 3;
    if (house->ghosts[ghost] == 1) {
        house->ghosts[ghost] = 0;
        printf("You encountered a ghost in room %d!\n", room);
    }
}

// Simulate haunted house escape
void escape_haunted_house(HauntedHouse *house) {
    for (int i = 0; i < 3; i++) {
        if (house->visitors[i] == 1) {
            house->visitors[i] = 0;
            return;
        }
    }
}

// Main function
int main() {
    // Initialize haunted house
    HauntedHouse house;
    init_haunted_house(&house);

    // Simulate haunted house visit
    visit_haunted_house(&house);

    // Simulate haunted house encounter
    encounter_ghost(&house, 2);

    // Simulate haunted house escape
    escape_haunted_house(&house);

    return 0;
}