//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];

int main() {
    srand(time(NULL));

    // Initialize the maze and visited arrays
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j] = 1;
            visited[i][j] = 0;
        }
    }

    // Generate the maze
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    while (1) {
        // Mark the current cell as visited
        visited[x][y] = 1;

        // Choose a random direction to move
        int direction = rand() % 4;

        // Move in the chosen direction
        switch (direction) {
            case 0:  // Up
                if (x > 0 && !visited[x - 1][y]) {
                    maze[x][y] = 0;
                    x--;
                }
                break;
            case 1:  // Down
                if (x < WIDTH - 1 && !visited[x + 1][y]) {
                    maze[x][y] = 0;
                    x++;
                }
                break;
            case 2:  // Left
                if (y > 0 && !visited[x][y - 1]) {
                    maze[x][y] = 0;
                    y--;
                }
                break;
            case 3:  // Right
                if (y < HEIGHT - 1 && !visited[x][y + 1]) {
                    maze[x][y] = 0;
                    y++;
                }
                break;
        }

        // Check if the maze is complete
        int count = 0;
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (visited[i][j]) {
                    count++;
                }
            }
        }
        if (count == WIDTH * HEIGHT) {
            break;
        }
    }

    // Print the maze
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}