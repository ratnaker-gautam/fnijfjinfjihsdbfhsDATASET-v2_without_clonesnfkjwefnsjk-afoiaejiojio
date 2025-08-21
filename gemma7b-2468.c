//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SIZE 10
#define MAX_BALL_SIZE 5

int main() {
    int x_paddle_1 = MAX_PADDLE_SIZE / 2;
    int y_paddle_1 = MAX_PADDLE_SIZE - 1;
    int x_paddle_2 = MAX_PADDLE_SIZE / 2;
    int y_paddle_2 = 0;
    int ball_x = MAX_BALL_SIZE / 2;
    int ball_y = MAX_BALL_SIZE / 2;
    int direction = 1;

    time_t t = time(NULL);
    srand(t);

    while (1) {
        // Move the ball
        ball_x += direction * rand() % 3 - 1;
        ball_y += rand() % 2 - 1;

        // Check if the ball has hit a paddle
        if (ball_x + MAX_BALL_SIZE / 2 > x_paddle_1 && ball_x - MAX_BALL_SIZE / 2 < x_paddle_1 && ball_y == y_paddle_1) {
            direction *= -1;
        } else if (ball_x + MAX_BALL_SIZE / 2 > x_paddle_2 && ball_x - MAX_BALL_SIZE / 2 < x_paddle_2 && ball_y == y_paddle_2) {
            direction *= -1;
        }

        // Move the paddles
        if (ball_y > y_paddle_1) {
            y_paddle_1++;
        } else if (ball_y < y_paddle_1) {
            y_paddle_1--;
        }

        if (ball_y > y_paddle_2) {
            y_paddle_2++;
        } else if (ball_y < y_paddle_2) {
            y_paddle_2--;
        }

        // Draw the paddles and the ball
        printf("*********************************\n");
        printf("           /\n");
        printf("          |||\n");
        printf("          \__) |\n");
        printf("           \__/\n");
        printf("*********************************\n");
        printf("   %c %c %c  %c %c  %c   \n", ball_x, ball_y, x_paddle_1, y_paddle_1, x_paddle_2, y_paddle_2);
        printf("*********************************\n");

        // Sleep for a while
        sleep(1);
    }

    return 0;
}