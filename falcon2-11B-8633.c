//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int ball_x = 100;
    int ball_y = 100;
    int paddle_x = 100;
    int paddle_y = 100;
    int ball_speed = 2;
    int paddle_speed = 1;

    printf("Let's play Breakout!\n");

    while (1) {
        printf("Paddle position: (%d, %d)\n", paddle_x, paddle_y);
        printf("Ball position: (%d, %d)\n", ball_x, ball_y);

        if (ball_x + ball_speed >= 800 || ball_x + ball_speed <= 0) {
            ball_speed *= -1;
        }

        if (ball_y + ball_speed >= 400 || ball_y + ball_speed <= 0) {
            ball_speed *= -1;
        }

        if (paddle_y >= 400 || paddle_y <= 0) {
            paddle_speed *= -1;
        }

        if (ball_x + ball_speed >= paddle_x && ball_x + ball_speed <= paddle_x + 10 && ball_y + ball_speed >= paddle_y && ball_y + ball_speed <= paddle_y + 20) {
            ball_speed *= -1;
        }

        ball_x += ball_speed;
        ball_y += ball_speed;
        paddle_x += paddle_speed;
        paddle_y += paddle_speed;

        if (ball_y >= 400) {
            printf("You lose!\n");
            break;
        }

        if (ball_x >= 800) {
            printf("You win!\n");
            break;
        }

        sleep(1);
    }

    return 0;
}