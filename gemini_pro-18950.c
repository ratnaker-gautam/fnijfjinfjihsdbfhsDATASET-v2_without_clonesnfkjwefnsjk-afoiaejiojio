//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    srand(time(NULL));

    char grid[HEIGHT][WIDTH];
    int px = WIDTH / 2;
    int py = HEIGHT / 2;
    int bx = WIDTH / 2;
    int by = HEIGHT / 2;
    int dx = 1;
    int dy = 1;
    int score = 0;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }

    while (1) {
        // Draw the grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (i == py && j == px) {
                    grid[i][j] = '@';
                } else if (i == by && j == bx) {
                    grid[i][j] = 'o';
                } else {
                    grid[i][j] = ' ';
                }
            }
        }

        // Print the grid
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", grid[i][j]);
            }
            printf("\n");
        }

        // Move the player
        int ch = getchar();
        if (ch == 'a' && px > 0) {
            px--;
        } else if (ch == 'd' && px < WIDTH - 1) {
            px++;
        }

        // Move the ball
        bx += dx;
        by += dy;

        // Check if the ball hit the left or right wall
        if (bx == 0 || bx == WIDTH - 1) {
            dx *= -1;
        }

        // Check if the ball hit the top or bottom wall
        if (by == 0 || by == HEIGHT - 1) {
            dy *= -1;
        }

        // Check if the ball hit the player
        if (bx == px && by == py) {
            dy *= -1;
            score++;
        }

        // Check if the ball hit the bottom of the screen
        if (by == HEIGHT - 1) {
            printf("Game over! Score: %d\n", score);
            return 0;
        }

        // Move the AI opponent
        int ai_y = by;
        if (ai_y < py) {
            ai_y++;
        } else if (ai_y > py) {
            ai_y--;
        }

        // Check if the AI opponent hit the ball
        if (bx == WIDTH / 2 && by == ai_y) {
            dy *= -1;
        }

        // Sleep for a bit
        usleep(10000);
    }

    return 0;
}