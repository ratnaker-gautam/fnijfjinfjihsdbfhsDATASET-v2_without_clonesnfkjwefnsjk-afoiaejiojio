//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20

// Define the shape-shifting paddle
typedef struct Paddle {
    int x, y, dx, dy, w, h;
} Paddle;

// Function to move the paddle
void movePaddle(Paddle *paddle) {
    paddle->x += paddle->dx;
    paddle->y += paddle->dy;

    // Boundary checks
    if (paddle->x < 0) {
        paddle->x = 0;
    } else if (paddle->x >= WIDTH - paddle->w) {
        paddle->x = WIDTH - paddle->w - 1;
    }

    if (paddle->y < 0) {
        paddle->y = 0;
    } else if (paddle->y >= HEIGHT - paddle->h) {
        paddle->y = HEIGHT - paddle->h - 1;
    }
}

int main() {
    // Initialize the paddle
    Paddle paddle1 = {0, 0, 1, 1, 5, 10};
    Paddle paddle2 = {WIDTH - 5 - 1, HEIGHT - 10 - 1, -1, -1, 5, 10};

    // Initialize the ball
    int ballx = WIDTH / 2;
    int bally = HEIGHT / 2;
    int balldx = 1;
    int balldy = -1;

    // Seed the random number generator
    srand(time(NULL));

    // Game loop
    while (1) {
        // Move the paddles
        movePaddle(&paddle1);
        movePaddle(&paddle2);

        // Update the ball
        ballx += balldx;
        bally += balldy;

        // Boundary checks
        if (ballx < 0) {
            balldx = 1;
        } else if (ballx >= WIDTH) {
            balldx = -1;
        }

        if (bally < 0) {
            balldy = 1;
        } else if (bally >= HEIGHT) {
            balldy = -1;
        }

        // Check if the ball has hit a paddle
        if (ballx >= paddle1.x && ballx <= paddle1.x + paddle1.w && bally >= paddle1.y && bally <= paddle1.y + paddle1.h) {
            balldy = -balldy;
        } else if (ballx >= paddle2.x && ballx <= paddle2.x + paddle2.w && bally >= paddle2.y && bally <= paddle2.y + paddle2.h) {
            balldy = -balldy;
        }

        // Display the game
        system("clear");
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x == ballx && y == bally) {
                    printf("o ");
                } else if (x == paddle1.x && y >= paddle1.y && y < paddle1.y + paddle1.h) {
                    printf("P ");
                } else if (x == paddle2.x && y >= paddle2.y && y < paddle2.y + paddle2.h) {
                    printf("p ");
                } else {
                    printf(" ");
                }
            }

            printf("\n");
        }

        // Sleep
        sleep(0.05);
    }

    return 0;
}