//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>

void main(void)
{
    int height = 10, width = 10, i, j, k, count;
    int ball_x = 5, ball_y = 5, ball_speed_x = 2, ball_speed_y = 2;
    int paddle_x = 0, paddle_y = height - 1, paddle_speed = 1;
    int paddle_y_change = 0;
    int ball_x_change = 0, ball_y_change = 0;
    int score = 0;

    printf("Welcome to the Breakout game!\n");
    printf("Press any key to start...\n");
    getchar();

    printf("Press 'w' to move the paddle up.\n");
    printf("Press's' to move the paddle down.\n");
    printf("Press 'a' to move the paddle left.\n");
    printf("Press 'd' to move the paddle right.\n");
    printf("Press 'e' to start the ball.\n");

    while (1) {
        if (ball_x == width || ball_x == 0) {
            ball_x_change = -ball_speed_x;
        }
        if (ball_y == height || ball_y == 0) {
            ball_y_change = -ball_speed_y;
        }
        if (paddle_x == width || paddle_x == 0) {
            paddle_x = 0;
        }
        if (paddle_y == height || paddle_y == 0) {
            paddle_y = height - 1;
        }
        if (paddle_y < 0) {
            paddle_y = 0;
        }
        if (paddle_y > height - 1) {
            paddle_y = height - 1;
        }
        if (paddle_y_change == 1) {
            paddle_y -= paddle_speed;
        }
        if (paddle_y_change == -1) {
            paddle_y += paddle_speed;
        }
        if (paddle_y_change == 0) {
            paddle_y_change = 1;
        }

        ball_x += ball_x_change;
        ball_y += ball_y_change;

        printf("Ball position: (%d, %d)\n", ball_x, ball_y);
        printf("Paddle position: (%d, %d)\n", paddle_x, paddle_y);

        for (i = 0; i < height; i++) {
            for (j = 0; j < width; j++) {
                if (j == ball_x && i == ball_y) {
                    printf(" *");
                } else if (j == paddle_x && i == paddle_y) {
                    printf("P");
                } else {
                    printf(".");
                }
            }
            printf("\n");
        }

        if (ball_y == height && ball_x == width) {
            printf("Congratulations! You win!\n");
            break;
        }

        if (ball_y == 0 || ball_y == height) {
            printf("You lose...\n");
            break;
        }

        if (ball_x == 0 || ball_x == width) {
            score++;
            printf("Score: %d\n", score);
        }
    }

    return 0;
}