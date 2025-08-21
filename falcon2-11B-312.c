//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int speed;
    int direction;
} Ball;

typedef struct {
    int x;
    int y;
    int speed;
} Paddle;

int main() {
    srand(time(0));

    // Initializing ball and paddles
    Ball ball = {.x = 100,.y = 100,.speed = 2,.direction = 1};
    Paddle paddle = {.x = 150,.y = 150,.speed = 2};

    while (1) {
        // Update ball position
        ball.y += ball.speed;

        // Check collision with top and bottom
        if (ball.y < 0 || ball.y > 200) {
            ball.speed = -ball.speed;
        }

        // Update paddle position
        paddle.y += paddle.speed;

        // Check collision with ball
        if (ball.y == paddle.y && abs(ball.x - paddle.x) < 15) {
            ball.direction = -ball.direction;
        }

        // Update ball direction
        ball.y -= 1;
        ball.speed += 1;

        // Draw
        printf("Y: %d, X: %d, Speed: %d\n", ball.y, ball.x, ball.speed);
        printf("Y: %d, X: %d, Speed: %d\n", paddle.y, paddle.x, paddle.speed);

        // Sleep for 20ms
        usleep(20000);
    }

    return 0;
}