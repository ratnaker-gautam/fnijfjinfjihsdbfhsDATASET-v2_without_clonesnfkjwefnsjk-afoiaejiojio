//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];

void printMaze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Initialize the maze with walls
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = '#';
        }
    }

    // Create the starting point
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    maze[y][x] = 'S';

    // Create the ending point
    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    maze[y][x] = 'E';

    // Generate the maze
    int directions[] = {0, 1, 2, 3};
    while (1) {
        // Get the current position
        x = rand() % WIDTH;
        y = rand() % HEIGHT;

        // Check if the current position is a wall
        if (maze[y][x] == '#') {
            // Shuffle the directions
            for (int i = 0; i < 4; i++) {
                int r = rand() % 4;
                int temp = directions[i];
                directions[i] = directions[r];
                directions[r] = temp;
            }

            // Try each direction
            for (int i = 0; i < 4; i++) {
                int dx = 0, dy = 0;
                switch (directions[i]) {
                    case 0:
                        dx = -1;
                        break;
                    case 1:
                        dy = -1;
                        break;
                    case 2:
                        dx = 1;
                        break;
                    case 3:
                        dy = 1;
                        break;
                }

                // Check if the next position is a wall
                if (maze[y + dy][x + dx] == '#') {
                    // Create a path
                    maze[y][x] = ' ';
                    maze[y + dy][x + dx] = ' ';
                }
            }
        }

        // Check if the maze is complete
        int count = 0;
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (maze[i][j] == ' ') {
                    count++;
                }
            }
        }

        if (count >= WIDTH * HEIGHT * 0.5) {
            break;
        }
    }

    // Print the maze
    printMaze();

    return 0;
}