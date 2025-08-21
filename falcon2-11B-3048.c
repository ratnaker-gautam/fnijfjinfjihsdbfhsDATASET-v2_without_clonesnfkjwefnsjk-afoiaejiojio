//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: careful
#include <stdio.h>

int main() {
    int width = 10;
    int height = 10;
    int x = 5;
    int y = 5;
    int dx = 1;
    int dy = 1;
    int maze[height][width];

    // Fill in the maze with walls
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            maze[i][j] = 1;
        }
    }

    // Draw the Pac-Man character
    maze[y][x] = 0;

    // Draw the walls
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (maze[i][j] == 1) {
                printf("-");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }

    // Move Pac-Man
    while (1) {
        // Move Pac-Man
        maze[y][x] = maze[y + dy][x + dx];
        maze[y + dy][x + dx] = maze[y][x];
        maze[y][x] = 0;

        // Draw the maze
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (maze[i][j] == 1) {
                    printf("-");
                } else if (maze[i][j] == 0) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Check for collisions
        if (maze[y][x + 1] == 1 || maze[y][x - 1] == 1 || maze[y + 1][x] == 1 || maze[y - 1][x] == 1) {
            // Pac-Man collided with a wall
            dx = -dx;
            dy = -dy;
        }

        // Move Pac-Man
        maze[y][x] = maze[y + dy][x + dx];
        maze[y + dy][x + dx] = maze[y][x];
        maze[y][x] = 0;

        // Draw the maze
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (maze[i][j] == 1) {
                    printf("-");
                } else if (maze[i][j] == 0) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Move Pac-Man
        maze[y][x] = maze[y + dy][x + dx];
        maze[y + dy][x + dx] = maze[y][x];
        maze[y][x] = 0;

        // Draw the maze
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (maze[i][j] == 1) {
                    printf("-");
                } else if (maze[i][j] == 0) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    return 0;
}