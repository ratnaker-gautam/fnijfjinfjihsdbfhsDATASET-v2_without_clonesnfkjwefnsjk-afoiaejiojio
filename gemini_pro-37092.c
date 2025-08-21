//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH  80
#define HEIGHT 25

int main() {
    int x, y, dx, dy, score, lives, level;
    int aliens[HEIGHT][WIDTH];
    int bullets[HEIGHT][WIDTH];

    // Initialize the game
    srand(time(NULL));
    x = WIDTH / 2;
    y = HEIGHT - 1;
    dx = 0;
    dy = 0;
    score = 0;
    lives = 3;
    level = 1;

    // Initialize the aliens
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            aliens[i][j] = rand() % 2;
        }
    }

    // Initialize the bullets
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            bullets[i][j] = 0;
        }
    }

    // Game loop
    while (lives > 0) {
        // Update the player's position
        x += dx;
        y += dy;

        // Check for collisions with the aliens
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                if (aliens[i][j] && x == j && y == i) {
                    lives--;
                    aliens[i][j] = 0;
                }
            }
        }

        // Check for collisions with the bullets
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                if (bullets[i][j] && x == j && y == i) {
                    score++;
                    bullets[i][j] = 0;
                }
            }
        }

        // Move the aliens down
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                if (aliens[i][j]) {
                    aliens[i][j] = aliens[i + 1][j];
                }
            }
        }

        // Check for game over
        if (lives == 0) {
            printf("Game over!\n");
            break;
        }

        // Check for a new level
        if (score >= 1000 * level) {
            level++;
            for (int i = 0; i < HEIGHT; ++i) {
                for (int j = 0; j < WIDTH; ++j) {
                    aliens[i][j] = rand() % 2;
                }
            }
        }

        // Draw the game
        printf("\033[2J");
        for (int i = 0; i < HEIGHT; ++i) {
            for (int j = 0; j < WIDTH; ++j) {
                if (aliens[i][j]) {
                    printf("#");
                } else if (bullets[i][j]) {
                    printf("|");
                } else if (x == j && y == i) {
                    printf("@");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("Score: %d\n", score);
        printf("Lives: %d\n", lives);

        // Wait for the player to input
        usleep(100000);
        dx = 0;
        dy = 0;
        char c = getchar();
        switch (c) {
        case 'a':
            dx = -1;
            break;
        case 'd':
            dx = 1;
            break;
        case 'w':
            dy = -1;
            break;
        case 's':
            dy = 1;
            break;
        case ' ':
            bullets[y - 1][x] = 1;
            break;
        }
    }

    return 0;
}