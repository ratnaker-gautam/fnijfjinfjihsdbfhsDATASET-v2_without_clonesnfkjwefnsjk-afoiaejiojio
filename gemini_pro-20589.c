//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char maze[HEIGHT][WIDTH];

void generateMaze() {
    int x, y;
    
    // Initialize the maze to be all walls
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            maze[y][x] = '#';
        }
    }

    // Create the starting point
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    maze[y][x] = ' ';

    // Generate the maze recursively
    generateMazeRecursive(x, y);
}

void generateMazeRecursive(int x, int y) {
    int directions[4] = {0, 1, 2, 3};
    int i, new_x, new_y;

    // Shuffle the directions to randomize the order in which they are tried
    for (i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    // Try each direction in the shuffled order
    for (i = 0; i < 4; i++) {
        switch (directions[i]) {
            case 0:  // North
                new_x = x;
                new_y = y - 1;
                break;
            case 1:  // East
                new_x = x + 1;
                new_y = y;
                break;
            case 2:  // South
                new_x = x;
                new_y = y + 1;
                break;
            case 3:  // West
                new_x = x - 1;
                new_y = y;
                break;
        }

        // Check if the new position is valid
        if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && maze[new_y][new_x] == '#') {
            // Mark the new position as part of the maze
            maze[new_y][new_x] = ' ';

            // Recursively generate the maze from the new position
            generateMazeRecursive(new_x, new_y);
        }
    }
}

void printMaze() {
    int x, y;

    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the maze
    generateMaze();

    // Print the maze
    printMaze();

    return 0;
}