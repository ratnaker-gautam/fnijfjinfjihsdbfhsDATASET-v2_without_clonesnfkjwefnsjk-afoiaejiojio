//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    int i, j, k, l;
    int grid[WIDTH][HEIGHT];
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int ball_dx = 1;
    int ball_dy = 1;
    int paddle_x = WIDTH / 2 - 5;
    int paddle_length = 10;
    int score = 0;
    int lives = 3;
    int level = 1;
    int level_progress = 0;
    int level_bricks = 0;
    int game_over = 0;

    // Initialize the grid
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j] = 0;
        }
    }

    // Create the bricks
    for (i = 0; i < WIDTH; i += 8) {
        for (j = 0; j < HEIGHT - 10; j += 4) {
            for (k = 0; k < 8; k++) {
                for (l = 0; l < 4; l++) {
                    grid[i + k][j + l] = 1;
                }
            }
            level_bricks++;
        }
    }

    // Game loop
    while (!game_over) {
        // Update the ball position
        ball_x += ball_dx;
        ball_y += ball_dy;

        // Check for collisions with the walls
        if (ball_x < 0 || ball_x >= WIDTH) {
            ball_dx *= -1;
        }
        if (ball_y < 0) {
            ball_dy *= -1;
        }

        // Check for collisions with the paddle
        if (ball_y >= HEIGHT - 2 && ball_x >= paddle_x && ball_x < paddle_x + paddle_length) {
            ball_dy *= -1;
        }

        // Check for collisions with the bricks
        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                if (grid[i][j] == 1 && ball_x >= i && ball_x < i + 8 && ball_y >= j && ball_y < j + 4) {
                    grid[i][j] = 0;
                    ball_dy *= -1;
                    score++;
                    level_progress++;
                }
            }
        }

        // Check for game over
        if (ball_y >= HEIGHT) {
            lives--;
            if (lives == 0) {
                game_over = 1;
            } else {
                ball_x = WIDTH / 2;
                ball_y = HEIGHT / 2;
                ball_dx = 1;
                ball_dy = 1;
                paddle_x = WIDTH / 2 - 5;
            }
        }

        // Check for level completion
        if (level_progress == level_bricks) {
            level++;
            level_progress = 0;
            level_bricks = 0;
            for (i = 0; i < WIDTH; i += 8) {
                for (j = 0; j < HEIGHT - 10; j += 4) {
                    for (k = 0; k < 8; k++) {
                        for (l = 0; l < 4; l++) {
                            grid[i + k][j + l] = 1;
                        }
                    }
                    level_bricks++;
                }
            }
        }

        // Draw the screen
        system("clear");
        printf("Score: %d\nLives: %d\nLevel: %d\n", score, lives, level);
        for (i = 0; i < WIDTH; i++) {
            for (j = 0; j < HEIGHT; j++) {
                if (grid[i][j] == 1) {
                    printf("[]");
                } else if (i == ball_x && j == ball_y) {
                    printf("O");
                } else if (j == HEIGHT - 2 && i >= paddle_x && i < paddle_x + paddle_length) {
                    printf("=");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Get input from the player
        char input = getchar();
        if (input == 'a') {
            paddle_x--;
        } else if (input == 'd') {
            paddle_x++;
        }

        // Sleep for a while
        usleep(10000);
    }

    // Game over screen
    system("clear");
    printf("Game over!\nScore: %d\n", score);

    return 0;
}