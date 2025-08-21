//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0)); // seed the random number generator

    // Initialize the haunted house
    printf("Welcome to the Haunted House Simulator!\n");
    printf("Your goal is to explore the haunted house and find the exit.\n");
    printf("Good luck!\n");

    // Start the simulation
    int x = 0, y = 0;
    char direction = 'N';

    while (1) {
        // Move the player
        if (direction == 'N') {
            y += rand() % 2 - 1;
        } else if (direction == 'S') {
            y -= rand() % 2 - 1;
        } else if (direction == 'E') {
            x += rand() % 2 - 1;
        } else if (direction == 'W') {
            x -= rand() % 2 - 1;
        }

        // Check if the player has reached the exit
        if (x == -10 && y == -10) {
            printf("Congratulations! You have escaped the haunted house.\n");
            break;
        }

        // Check for encounters
        int encounter = rand() % 5;

        if (encounter == 0) {
            printf("You hear a loud creaking noise.\n");
        } else if (encounter == 1) {
            printf("You see a ghostly figure in the corner of your eye.\n");
        } else if (encounter == 2) {
            printf("You hear a loud thud behind you.\n");
        } else if (encounter == 3) {
            printf("You feel a cold breeze on your neck.\n");
        } else if (encounter == 4) {
            printf("You hear the sound of something shuffling around.\n");
        }

        // Update the player's direction
        if (x == -10 && y == -10) {
            direction = 'E';
        } else {
            direction = (direction == 'N')? 'S' : (direction == 'S')? 'N' : (direction == 'E')? 'W' : 'E';
        }

        // Print the updated player position
        printf("X: %d, Y: %d\n", x, y);
    }

    return 0;
}