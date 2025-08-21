//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

#define GRID_SIZE 20

int main() {
    int x = 10, y = 10, direction = RIGHT, ball_x = 0, ball_y = 0;
    char grid[GRID_SIZE][GRID_SIZE] = {'#'};

    // Initialize the grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = '.';
        }
    }

    // Place the ball
    grid[ball_x][ball_y] = 'O';

    // Game loop
    while (1) {
        // Move the ball
        switch (direction) {
            case LEFT:
                ball_x--;
                break;
            case RIGHT:
                ball_x++;
                break;
            case UP:
                ball_y--;
                break;
            case DOWN:
                ball_y++;
                break;
        }

        // Check if the ball has hit a wall
        if (grid[ball_x][ball_y] == '#') {
            direction = (direction + 1) % 4;
            ball_x = x;
            ball_y = y;
        }

        // Draw the grid
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                printf("%c ", grid[i][j]);
            }
            printf("\n");
        }

        // Sleep
        sleep(1);
    }

    return 0;
}