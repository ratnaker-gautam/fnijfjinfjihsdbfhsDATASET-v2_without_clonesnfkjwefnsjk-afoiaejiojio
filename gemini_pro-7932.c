//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
    int w, h;
} Paddle;

Ball ball;
Paddle paddle;

int bricks[WIDTH][HEIGHT];

int main() {
    srand(time(NULL));

    // Initialize the ball
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;
    ball.dx = 1;
    ball.dy = -1;

    // Initialize the paddle
    paddle.x = WIDTH / 2;
    paddle.y = HEIGHT - 1;
    paddle.w = 10;
    paddle.h = 1;

    // Initialize the bricks
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            bricks[i][j] = 1;
        }
    }

    // Main game loop
    while (1) {
        // Update the ball's position
        ball.x += ball.dx;
        ball.y += ball.dy;

        // Check for collision with the left or right wall
        if (ball.x < 0 || ball.x > WIDTH) {
            ball.dx *= -1;
        }

        // Check for collision with the top wall
        if (ball.y < 0) {
            ball.dy *= -1;
        }

        // Check for collision with the bottom wall
        if (ball.y > HEIGHT) {
            // Game over
            printf("Game over!\n");
            exit(0);
        }

        // Check for collision with the paddle
        if (ball.x >= paddle.x && ball.x <= paddle.x + paddle.w && ball.y == paddle.y) {
            ball.dy *= -1;
        }

        // Check for collision with a brick
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (bricks[i][j] && ball.x >= i && ball.x <= i + 1 && ball.y >= j && ball.y <= j + 1) {
                    bricks[i][j] = 0;
                    ball.dy *= -1;

                    // Check if the player has won
                    int count = 0;
                    for (int i = 0; i < WIDTH; i++) {
                        for (int j = 0; j < HEIGHT; j++) {
                            if (bricks[i][j]) {
                                count++;
                            }
                        }
                    }

                    if (count == 0) {
                        printf("You win!\n");
                        exit(0);
                    }
                }
            }
        }

        // Draw the game
        system("clear");

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (bricks[j][i]) {
                    printf("=");
                } else if (i == ball.y && j == ball.x) {
                    printf("O");
                } else if (i == paddle.y && j >= paddle.x && j < paddle.x + paddle.w) {
                    printf("|");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Handle input
        char ch = getchar();
        switch (ch) {
            case 'a':
                if (paddle.x > 0) {
                    paddle.x--;
                }
                break;
            case 'd':
                if (paddle.x + paddle.w < WIDTH) {
                    paddle.x++;
                }
                break;
        }

        usleep(10000);
    }

    return 0;
}