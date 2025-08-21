//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

// Maze representation
int maze[HEIGHT][WIDTH];

// Directions
enum {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// Recursive function to generate a maze
void generateMaze(int x, int y) {
    // Mark the current cell as visited
    maze[y][x] = 1;

    // Randomly choose a direction to explore
    int directions[4] = {NORTH, EAST, SOUTH, WEST};
    for (int i = 0; i < 4; i++) {
        int index = rand() % 4;
        int direction = directions[index];

        // Check if the chosen direction is valid
        int nx, ny;
        switch (direction) {
            case NORTH:
                nx = x;
                ny = y - 1;
                break;
            case EAST:
                nx = x + 1;
                ny = y;
                break;
            case SOUTH:
                nx = x;
                ny = y + 1;
                break;
            case WEST:
                nx = x - 1;
                ny = y;
                break;
        }

        // If the chosen direction is valid, explore it
        if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && !maze[ny][nx]) {
            // Recursively generate the maze in the chosen direction
            generateMaze(nx, ny);

            // Remove the wall between the current cell and the chosen direction
            switch (direction) {
                case NORTH:
                    maze[y][x] |= (1 << NORTH);
                    maze[ny][nx] |= (1 << SOUTH);
                    break;
                case EAST:
                    maze[y][x] |= (1 << EAST);
                    maze[ny][nx] |= (1 << WEST);
                    break;
                case SOUTH:
                    maze[y][x] |= (1 << SOUTH);
                    maze[ny][nx] |= (1 << NORTH);
                    break;
                case WEST:
                    maze[y][x] |= (1 << WEST);
                    maze[ny][nx] |= (1 << EAST);
                    break;
            }
        }
    }
}

// Print the maze to the console
void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] & (1 << NORTH)) {
                printf("+--");
            } else {
                printf("+  ");
            }
        }
        printf("+\n");

        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] & (1 << WEST)) {
                printf("|  ");
            } else {
                printf("   ");
            }
        }
        printf("|\n");
    }

    for (int x = 0; x < WIDTH; x++) {
        printf("+--");
    }
    printf("+\n");
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the maze
    generateMaze(0, 0);

    // Print the maze to the console
    printMaze();

    return 0;
}