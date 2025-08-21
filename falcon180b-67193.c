//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Define the size of the haunted house
    int width = 20;
    int height = 10;

    // Define the starting position of the player
    int playerX = 0;
    int playerY = 0;

    // Define the layout of the haunted house
    int layout[height][width];

    // Initialize the haunted house layout
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            layout[i][j] = rand() % 2;
        }
    }

    // Define the possible directions the player can move
    enum { UP, DOWN, LEFT, RIGHT } direction;

    // Define the possible events that can occur in the haunted house
    enum { GHOST, TREASURE, TRAP } event;

    // Initialize the game
    int gameOver = 0;
    while (!gameOver) {
        // Print the current layout of the haunted house
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (layout[i][j] == 0) {
                    printf(" ");
                } else {
                    printf("#");
                }
            }
            printf("\n");
        }

        // Print the current position of the player
        printf("You are at position (%d, %d).\n", playerX, playerY);

        // Ask the player for input
        printf("Enter a direction (up, down, left, right): ");
        scanf("%s", &direction);

        // Move the player in the specified direction
        switch (direction) {
            case UP:
                playerY--;
                break;
            case DOWN:
                playerY++;
                break;
            case LEFT:
                playerX--;
                break;
            case RIGHT:
                playerX++;
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        // Check if the player has reached the edge of the haunted house
        if (playerX < 0 || playerX >= width || playerY < 0 || playerY >= height) {
            printf("You have reached the edge of the haunted house.\n");
            gameOver = 1;
            continue;
        }

        // Check if the player has encountered an event
        int eventX = playerX;
        int eventY = playerY;
        if (layout[eventY][eventX] == GHOST) {
            printf("You have encountered a ghost!");
            gameOver = 1;
        } else if (layout[eventY][eventX] == TREASURE) {
            printf("You have found a treasure!");
        } else if (layout[eventY][eventX] == TRAP) {
            printf("You have fallen into a trap!");
            gameOver = 1;
        }
    }

    return 0;
}