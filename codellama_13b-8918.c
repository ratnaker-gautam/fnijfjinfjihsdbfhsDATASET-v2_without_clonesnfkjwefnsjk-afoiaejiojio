//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: distributed
/*
 * Haunted House Simulator
 * Distributed version
 *
 * This program simulates a haunted house with multiple ghosts.
 * The ghosts are distributed across multiple nodes.
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_GHOSTS 5
#define MAX_GHOST_NAME_LEN 20

// Struct to hold ghost information
typedef struct {
    char name[MAX_GHOST_NAME_LEN];
    int ghost_id;
    int haunted_room;
    int haunted_object;
    int x_pos;
    int y_pos;
} ghost_t;

// Function to print the ghost's name and location
void print_ghost(ghost_t *ghost) {
    printf("Ghost: %s is in room %d, object %d, at (%d, %d)\n", ghost->name, ghost->haunted_room, ghost->haunted_object, ghost->x_pos, ghost->y_pos);
}

// Function to initialize the ghosts
void init_ghosts(ghost_t *ghosts) {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].ghost_id = i;
        ghosts[i].haunted_room = rand() % 10;
        ghosts[i].haunted_object = rand() % 10;
        ghosts[i].x_pos = rand() % 10;
        ghosts[i].y_pos = rand() % 10;
    }
}

// Function to move the ghosts
void move_ghosts(ghost_t *ghosts) {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].x_pos += rand() % 3 - 1;
        ghosts[i].y_pos += rand() % 3 - 1;
    }
}

// Function to print the ghosts' location
void print_ghosts(ghost_t *ghosts) {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        print_ghost(&ghosts[i]);
    }
}

// Function to simulate the haunted house
void haunted_house(ghost_t *ghosts) {
    // Initialize the ghosts
    init_ghosts(ghosts);

    // Simulate the haunted house
    while (1) {
        // Move the ghosts
        move_ghosts(ghosts);

        // Print the ghosts' location
        print_ghosts(ghosts);

        // Sleep for 1 second
        sleep(1);
    }
}

int main() {
    // Create an array of ghost structs
    ghost_t ghosts[NUM_GHOSTS];

    // Start the haunted house simulation
    haunted_house(ghosts);

    return 0;
}