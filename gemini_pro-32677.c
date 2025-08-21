//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Romeo and Juliet style maze generator
int main() {
    // Initializing the random seed
    srand(time(NULL));

    // Defining the size of the maze
    int size = 10;

    // Creating the maze
    int maze[size][size];
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            maze[i][j] = 0;
        }
    }

    // Setting the starting and ending points of the maze
    int start_x = 0;
    int start_y = 0;
    int end_x = size - 1;
    int end_y = size - 1;

    // Generating the maze
    while (start_x != end_x || start_y != end_y) {
        // Getting a random direction
        int direction = rand() % 4;

        // Moving in the random direction
        switch (direction) {
            case 0:  // Up
                if (start_y > 0 && maze[start_y - 1][start_x] == 0) {
                    start_y--;
                    maze[start_y][start_x] = 1;
                }
                break;
            case 1:  // Down
                if (start_y < size - 1 && maze[start_y + 1][start_x] == 0) {
                    start_y++;
                    maze[start_y][start_x] = 1;
                }
                break;
            case 2:  // Left
                if (start_x > 0 && maze[start_y][start_x - 1] == 0) {
                    start_x--;
                    maze[start_y][start_x] = 1;
                }
                break;
            case 3:  // Right
                if (start_x < size - 1 && maze[start_y][start_x + 1] == 0) {
                    start_x++;
                    maze[start_y][start_x] = 1;
                }
                break;
        }
    }

    // Printing the maze
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}