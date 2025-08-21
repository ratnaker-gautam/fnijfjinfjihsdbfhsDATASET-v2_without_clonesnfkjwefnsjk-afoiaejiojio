//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0)); // Initialize random seed

    int width = 10; // Maze width
    int height = 10; // Maze height

    int maze[width][height]; // Create a 2D array to store the maze

    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            maze[i][j] = rand() % 2 + 1; // Generate random numbers for the maze
        }
    }

    int x = 0; // Starting position (row)
    int y = 0; // Starting position (column)

    int direction = 1; // Initial direction is up

    printf("Maze:\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", maze[x][y]);
        }
        printf("\n");
    }

    while (1) {
        if (maze[x][y] == 0) {
            break;
        }

        if (direction == 1) { // Up
            y--;
        } else if (direction == 2) { // Right
            x++;
        } else if (direction == 3) { // Down
            y++;
        } else if (direction == 4) { // Left
            x--;
        }

        if (x < 0 || x >= width || y < 0 || y >= height) {
            printf("You have reached the edge of the maze!\n");
            break;
        }

        maze[x][y] = 0; // Mark the position as visited

        printf("Maze:\n");
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                printf("%d ", maze[x][y]);
            }
            printf("\n");
        }

        printf("Direction: %d\n", direction);
        direction = (direction + 1) % 4; // Change direction

        if (direction == 1) { // Up
            y--;
        } else if (direction == 2) { // Right
            x++;
        } else if (direction == 3) { // Down
            y++;
        } else if (direction == 4) { // Left
            x--;
        }
    }

    return 0;
}