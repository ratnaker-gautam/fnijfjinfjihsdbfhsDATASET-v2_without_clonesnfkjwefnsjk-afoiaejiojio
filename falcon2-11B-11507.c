//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int x_pos = 100;
    int y_pos = 100;
    int paddle_size = 10;
    int ball_size = 10;
    int ball_speed_x = 5;
    int ball_speed_y = 5;
    int paddle_speed = 5;

    int paddle_x = x_pos - paddle_size;
    int paddle_y = y_pos;

    int ball_x = x_pos + ball_size;
    int ball_y = y_pos + ball_size;

    int score_left = 0;
    int score_right = 0;

    srand(time(0));

    while (1) {
        int key = getchar();

        if (key == 'w') {
            paddle_y -= paddle_speed;
        } else if (key =='s') {
            paddle_y += paddle_speed;
        }

        if (ball_x >= x_pos + (2 * paddle_size) && ball_x <= x_pos + (paddle_size * 2)) {
            ball_speed_y *= -1;
        }

        if (ball_y >= y_pos + (2 * ball_size) && ball_y <= y_pos + (ball_size * 2)) {
            ball_speed_x *= -1;
        }

        if (ball_x + ball_size >= paddle_x && ball_x + ball_size <= paddle_x + paddle_size && ball_y <= paddle_y + paddle_size) {
            ball_speed_x *= -1;
            ball_speed_y *= -1;
        }

        if (ball_x <= 0) {
            ball_speed_x *= -1;
        } else if (ball_x + ball_size >= x_pos + (2 * paddle_size) && ball_x + ball_size <= x_pos + (paddle_size * 2)) {
            ball_speed_x *= -1;
        }

        if (ball_y + ball_size >= y_pos + (2 * ball_size) && ball_y + ball_size <= y_pos + (ball_size * 2)) {
            ball_speed_y *= -1;
        }

        if (ball_x + ball_speed_x <= 0) {
            ball_speed_x *= -1;
        } else if (ball_x + ball_size + ball_speed_x >= x_pos + (2 * paddle_size) && ball_x + ball_size + ball_speed_x <= x_pos + (paddle_size * 2)) {
            ball_speed_x *= -1;
        }

        if (ball_y + ball_speed_y <= 0) {
            ball_speed_y *= -1;
        } else if (ball_y + ball_size + ball_speed_y >= y_pos + (2 * ball_size) && ball_y + ball_size + ball_speed_y <= y_pos + (ball_size * 2)) {
            ball_speed_y *= -1;
        }

        if (ball_x <= 0) {
            score_left++;
        } else if (ball_x + ball_size >= x_pos + (2 * paddle_size) && ball_x + ball_size <= x_pos + (paddle_size * 2)) {
            score_right++;
        }

        printf("Score left: %d, Score right: %d\n", score_left, score_right);

        sleep(1);
    }

    return 0;
}