//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

int main() {
    int ball_x = WIDTH / 2;
    int ball_y = HEIGHT / 2;
    int paddle_x = WIDTH / 2 - 50;
    int paddle_y = HEIGHT - 20;

    int ball_dx = 3;
    int ball_dy = 3;

    int paddle_dx = 0;
    int paddle_dy = 0;

    int score1 = 0;
    int score2 = 0;

    int start = 1;

    while (start) {
        printf("Pong Game\n");

        srand(time(0));

        start = 0;

        while (1) {
            printf("\nBall: (%d, %d) Paddle: (%d, %d)\n", ball_x, ball_y, paddle_x, paddle_y);

            if (ball_x < 0 || ball_x > WIDTH)
                ball_dx = -ball_dx;
            if (ball_y < 0 || ball_y > HEIGHT)
                ball_dy = -ball_dy;

            if (paddle_x < 0)
                paddle_dx = -paddle_dx;
            if (paddle_x > WIDTH)
                paddle_dx = -paddle_dx;

            ball_x += ball_dx;
            ball_y += ball_dy;
            paddle_x += paddle_dx;
            paddle_y += paddle_dy;

            if (ball_x < 0) {
                score1++;
                ball_x = -ball_x;
                ball_dx = -ball_dx;
            }

            if (ball_x > WIDTH) {
                score2++;
                ball_x = -ball_x;
                ball_dx = -ball_dx;
            }

            if (ball_y < 0) {
                ball_y = 0;
                ball_dy = -ball_dy;
            }

            if (ball_y > HEIGHT) {
                ball_y = HEIGHT - 1;
                ball_dy = -ball_dy;
            }

            if (paddle_y < 0)
                paddle_y = 0;
            if (paddle_y > HEIGHT - 20)
                paddle_y = HEIGHT - 20;

            if (ball_x < paddle_x + 25 && ball_x > paddle_x - 25 && ball_y < paddle_y + 25 && ball_y > paddle_y - 25) {
                ball_dy *= -1;
            }

            if (score1 == 10 || score2 == 10) {
                start = 1;
            }
        }

        printf("\nPlayer 1 wins!\n");
        printf("Score: %d\n", score1);
        printf("Player 2 wins!\n");
        printf("Score: %d\n", score2);
    }

    return 0;
}