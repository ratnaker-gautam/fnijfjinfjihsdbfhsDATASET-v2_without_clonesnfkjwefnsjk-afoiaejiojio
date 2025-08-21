//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int ball_x = 100;
    int ball_y = 100;
    int paddle_x = 10;
    int paddle_y = 10;
    int paddle_speed = 2;
    int ball_speed = 4;
    int score1 = 0;
    int score2 = 0;

    srand(time(NULL));

    while (1) {
        printf("Paddle A: (%d, %d)\n", paddle_x, paddle_y);
        printf("Paddle B: (%d, %d)\n", ball_x, ball_y);

        if (ball_x >= 800 || ball_x <= 0) {
            ball_x = 100;
            ball_y = 100;
            score1++;
        }

        if (ball_y >= 800 || ball_y <= 0) {
            ball_y = 100;
            ball_x = 100;
            score2++;
        }

        if (ball_x >= paddle_x && ball_x <= paddle_x + paddle_speed) {
            ball_x += ball_speed;
        }

        if (ball_y >= paddle_y && ball_y <= paddle_y + paddle_speed) {
            ball_y += ball_speed;
        }

        if (ball_x + ball_speed >= 800) {
            ball_x = 100;
            ball_y = 100;
            score2++;
        }

        if (ball_y + ball_speed >= 800) {
            ball_x = 100;
            ball_y = 100;
            score1++;
        }

        if (ball_x >= 100 && ball_x <= 100 + paddle_speed) {
            if (ball_y >= 100 && ball_y <= 100 + paddle_speed) {
                ball_x += ball_speed;
            } else {
                ball_x -= ball_speed;
            }
        }

        if (ball_y >= 100 && ball_y <= 100 + paddle_speed) {
            if (ball_x >= 100 && ball_x <= 100 + paddle_speed) {
                ball_y += ball_speed;
            } else {
                ball_y -= ball_speed;
            }
        }

        printf("Paddle A: (%d, %d)\n", paddle_x, paddle_y);
        printf("Paddle B: (%d, %d)\n", ball_x, ball_y);
        printf("Score: %d - %d\n", score1, score2);

        if (score1 >= 10) {
            printf("Player 1 wins!\n");
            break;
        } else if (score2 >= 10) {
            printf("Player 2 wins!\n");
            break;
        }

        sleep(1);
    }

    return 0;
}