//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int width = 10, height = 10;
    int ball_x = (width / 2) - 1;
    int ball_y = (height / 2) - 1;
    int paddle_x = (width / 2);
    int paddle_y = (height - 1);
    int ball_speed = 1;
    int paddle_speed = 1;
    int score = 0;

    srand(time(NULL));

    while (1) {
        printf("Ball X: %d\n", ball_x);
        printf("Ball Y: %d\n", ball_y);
        printf("Paddle X: %d\n", paddle_x);
        printf("Paddle Y: %d\n", paddle_y);
        printf("Score: %d\n", score);

        printf("\nPress 'q' to quit.\n");

        int key = getchar();

        if (key == 'q') {
            break;
        }

        ball_x += ball_speed;
        ball_y += ball_speed;

        if (ball_x < 0 || ball_x > width - 1) {
            ball_speed = -ball_speed;
        }

        if (ball_y < 0 || ball_y > height - 1) {
            ball_speed = -ball_speed;
        }

        if (ball_x == paddle_x && ball_y == paddle_y) {
            ball_speed *= -1;
            score++;
        }

        paddle_x += paddle_speed;

        if (paddle_x < 0 || paddle_x > width - 1) {
            paddle_speed = -paddle_speed;
        }
    }

    return 0;
}