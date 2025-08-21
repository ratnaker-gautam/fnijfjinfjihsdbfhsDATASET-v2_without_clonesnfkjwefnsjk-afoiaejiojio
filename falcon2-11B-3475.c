//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BALL_SPEED 5
#define PADDLE_SPEED 3
#define WIDTH 800
#define HEIGHT 600

int main() {
    srand(time(NULL)); // seed the random number generator
    int ball_x = WIDTH / 2 - 5;
    int ball_y = HEIGHT / 2 - 5;
    int paddle_x = WIDTH / 2;
    int paddle_y = HEIGHT - 20;

    int paddle_speed = 0;
    int ball_speed = 0;

    while (1) {
        printf("Paddle X: %d\n", paddle_x);
        printf("Paddle Y: %d\n", paddle_y);
        printf("Ball X: %d\n", ball_x);
        printf("Ball Y: %d\n", ball_y);

        printf("Press any key to move the paddle left\n");
        getchar();
        if (ball_x < 0) {
            ball_x = 0;
        } else if (ball_x > WIDTH - 5) {
            ball_x = WIDTH - 5;
        } else if (ball_y < 0) {
            ball_y = 0;
        } else if (ball_y > HEIGHT - 5) {
            ball_y = HEIGHT - 5;
        }

        if (paddle_x < 0) {
            paddle_x = 0;
        } else if (paddle_x > WIDTH - 20) {
            paddle_x = WIDTH - 20;
        }

        if (ball_x > paddle_x) {
            ball_speed = BALL_SPEED;
        } else if (ball_x < paddle_x) {
            ball_speed = -BALL_SPEED;
        }

        if (ball_y > paddle_y) {
            paddle_speed = PADDLE_SPEED;
        } else if (ball_y < paddle_y) {
            paddle_speed = -PADDLE_SPEED;
        }

        ball_x += ball_speed;
        ball_y += ball_speed;
        paddle_x += paddle_speed;
        paddle_y += paddle_speed;

        printf("Press any key to move the paddle right\n");
        getchar();
    }

    return 0;
}