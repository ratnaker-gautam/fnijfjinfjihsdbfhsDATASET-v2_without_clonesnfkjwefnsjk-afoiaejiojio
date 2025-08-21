//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_GHOULS 5

// Define a structure for a ghost
typedef struct Ghost {
    char name[20];
    int room;
    int strength;
} Ghost;

// Create an array of ghosts
Ghost ghosts[NUM_GHOULS] = {
    {"Mary", 1, 3},
    {"Jack", 2, 2},
    {"Peter", 3, 4},
    {"Sarah", 4, 3},
    {"Thomas", 5, 2}
};

// Define the haunted house function
void haunted_house(void) {
    // Randomly select a ghost
    int ghost_index = rand() % NUM_GHOULS;

    // Get the ghost's name, room number, and strength
    Ghost ghost = ghosts[ghost_index];

    // Print the ghost's name
    printf("The spirit of %s appears!\n", ghost.name);

    // Print the ghost's location
    printf("It is currently in room %d.\n", ghost.room);

    // Print the ghost's strength
    printf("Its strength is %d.\n", ghost.strength);

    // Simulate the ghost's movement
    switch (ghost.strength) {
        case 1:
            printf("The ghost creeps slowly towards you...\n");
            break;
        case 2:
            printf("The ghost moves quickly towards you...\n");
            break;
        case 3:
            printf("The ghost charges at you...\n");
            break;
        case 4:
            printf("The ghost teleports to your location...\n");
            break;
        case 5:
            printf("The ghost's wrath is unleashed...\n");
            break;
    }

    // Play a spooky sound effect
    system("play spooky.wav");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Haunted house simulation
    haunted_house();

    return 0;
}