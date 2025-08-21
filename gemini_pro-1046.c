//GEMINI-pro DATASET v1.0 Category: Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    srand(time(NULL));

    int x = WIDTH / 2;
    int y = HEIGHT / 2;
    int dx = 1;
    int dy = 0;
    int score = 0;
    int lives = 3;
    int level = 1;

    char grid[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    while (lives > 0) {
        // Draw the game screen
        printf("\033[2J\033[H");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", grid[i][j]);
            }
            printf("\n");
        }

        // Update the player's position
        x += dx;
        y += dy;

        // Check for collisions with the walls
        if (x < 0 || x >= WIDTH) {
            dx *= -1;
        }
        if (y < 0 || y >= HEIGHT) {
            dy *= -1;
        }

        // Check for collisions with the obstacles
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 'X' && x == j && y == i) {
                    lives--;
                    x = WIDTH / 2;
                    y = HEIGHT / 2;
                }
            }
        }

        // Check for collisions with the goal
        if (x == WIDTH - 1 && y == HEIGHT - 1) {
            score++;
            level++;
            x = WIDTH / 2;
            y = HEIGHT / 2;

            // Generate a new level
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    if (rand() % 100 < level) {
                        grid[i][j] = 'X';
                    } else {
                        grid[i][j] = ' ';
                    }
                }
            }
        }

        // Draw the player
        grid[y][x] = 'O';

        // Draw the goal
        grid[HEIGHT - 1][WIDTH - 1] = 'G';

        // Print the status
        printf("Score: %d\nLives: %d\nLevel: %d\n", score, lives, level);
    }

    printf("Game over!\n");

    return 0;
}