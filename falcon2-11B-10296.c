//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 500
#define HEIGHT 400
#define PADDLE_WIDTH 5
#define PADDLE_HEIGHT 80
#define PADDLE_SPEED 5
#define BALL_RADIUS 2
#define BALL_SPEED 5

int main() {
    // Initialize paddle and ball positions
    int paddle_x = 250;
    int paddle_y = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    int ball_x = WIDTH / 2 - BALL_RADIUS;
    int ball_y = HEIGHT / 2 - BALL_RADIUS;

    // Main game loop
    while (1) {
        // Check for paddle movement
        int key = getch();
        if (key == 'w') {
            paddle_y -= PADDLE_SPEED;
        } else if (key =='s') {
            paddle_y += PADDLE_SPEED;
        }

        // Check for ball movement and bounce
        ball_x += BALL_SPEED;
        if (ball_x <= BALL_RADIUS || ball_x >= WIDTH - BALL_RADIUS) {
            ball_x = WIDTH / 2 - BALL_RADIUS;
            ball_y = HEIGHT / 2 - BALL_RADIUS;
        }
        if (ball_y <= BALL_RADIUS || ball_y >= HEIGHT - BALL_RADIUS) {
            ball_y = HEIGHT / 2 - BALL_RADIUS;
            ball_x = WIDTH / 2 - BALL_RADIUS;
        }

        // Check for collision with paddle
        if (ball_x >= paddle_x - BALL_RADIUS && ball_x <= paddle_x + PADDLE_WIDTH + BALL_RADIUS && ball_y <= paddle_y + BALL_RADIUS && ball_y >= paddle_y - BALL_RADIUS) {
            ball_x = WIDTH / 2 - BALL_RADIUS;
            ball_y = HEIGHT / 2 - BALL_RADIUS;
            ball_x += 2 * BALL_SPEED;
        }

        // Render the game
        printf("Paddle position: (%d, %d)\n", paddle_x, paddle_y);
        printf("Ball position: (%d, %d)\n", ball_x, ball_y);

        // Delay for smooth animation
        sleep(1);
    }

    return 0;
}