//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: complete
#include <stdlib.h>
#include <time.h>

#define WIDTH 5
#define HEIGHT 5

#define BALL_SIZE 2
#define PADDLE_SIZE 10

#define BALL_SPEED 5
#define PADDLE_SPEED 3

int main() {
    // Initialize the game variables
    int x = WIDTH / 2;
    int y = HEIGHT - 1;
    int dx = BALL_SPEED;
    int dy = -BALL_SPEED;
    int paddleX = WIDTH / 2 - PADDLE_SIZE / 2;
    int paddleY = HEIGHT - 1 - PADDLE_SIZE;

    // Initialize the game loop flag
    int gameLoop = 1;

    // Game loop
    while (gameLoop) {
        // Draw the game screen
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (j == x && y == i) {
                    printf("O");
                } else if (j == paddleX && y == paddleY) {
                    printf("P");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }

        // Move the ball
        x += dx * 0.05;
        y -= dy * 0.05;

        // Check if the ball has hit a wall
        if (x >= WIDTH - BALL_SIZE || x <= 0) {
            dx *= -1;
        }
        if (y <= 0) {
            dy *= -1;
        }

        // Move the paddle
        if (paddleX < 0) {
            paddleX = 0;
        }
        if (paddleX > WIDTH - PADDLE_SIZE) {
            paddleX = WIDTH - PADDLE_SIZE;
        }

        // Check if the paddle has hit the ball
        if (x >= paddleX && x <= paddleX + PADDLE_SIZE && y >= paddleY) {
            dy *= -1;
        }

        // Sleep for a while
        sleep(0.02);
    }

    return 0;
}