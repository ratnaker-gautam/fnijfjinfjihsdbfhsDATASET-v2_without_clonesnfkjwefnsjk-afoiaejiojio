//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 400
#define HEIGHT 300

int main(int argc, char *argv[]) {
    int paddle_pos = 200;
    int ball_pos = 200;
    int score = 0;

    int paddle_speed = 10;
    int ball_speed = 5;

    int paddle_x = paddle_pos;
    int paddle_y = 300;

    int ball_x = ball_pos;
    int ball_y = 200;

    srand(time(NULL));

    while (1) {
        printf("Score: %d\n", score);

        if (paddle_x > WIDTH - 1 || paddle_x < 0) {
            paddle_pos = (paddle_pos - paddle_speed) % WIDTH;
        }

        if (ball_x > WIDTH - 1 || ball_x < 0) {
            ball_pos = (ball_pos - ball_speed) % WIDTH;
        }

        if (ball_y > HEIGHT - 1) {
            score++;
            ball_pos = (ball_pos - ball_speed) % WIDTH;
            ball_y = 200;
        }

        if (ball_y < 0) {
            ball_pos = (ball_pos - ball_speed) % WIDTH;
            ball_y = 200;
        }

        if (ball_x == paddle_pos && ball_y == paddle_y) {
            ball_pos = (ball_pos - ball_speed) % WIDTH;
            ball_y = 200;
            score++;
        }

        printf("Ball x: %d, y: %d\n", ball_x, ball_y);
        printf("Paddle x: %d, y: %d\n", paddle_x, paddle_y);
        printf("\n");

        usleep(1000000); // 1 second delay
    }

    return 0;
}