//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: minimalist
#include <stdio.h>
#include <time.h>
#include <math.h>

int main()
{
    int score_a = 0, score_b = 0;
    int win_condition = 5;

    int width = 640;
    int height = 480;
    int paddle_height = 20;
    int ball_radius = 10;
    int paddle_speed = 5;
    int ball_speed = 10;
    int x_pos = width / 2 - paddle_height / 2;
    int y_pos = height / 2;
    int ball_x_pos = width / 2;
    int ball_y_pos = height / 2;
    int delta_x = ball_speed * cos(ball_x_pos * 3.14159 / 180);
    int delta_y = ball_speed * sin(ball_x_pos * 3.14159 / 180);

    int paddle_x_pos = x_pos;
    int paddle_y_pos = y_pos;
    int player_a_speed = paddle_speed;
    int player_b_speed = -paddle_speed;

    while (1) {
        printf("Score A: %d | Score B: %d\n", score_a, score_b);

        if (ball_y_pos <= ball_radius || ball_y_pos >= height - ball_radius) {
            delta_y = -delta_y;
        }

        if (ball_x_pos <= ball_radius || ball_x_pos >= width - ball_radius) {
            delta_x = -delta_x;
        }

        if (ball_x_pos < paddle_x_pos && fabs(delta_x) < paddle_height) {
            delta_x = -delta_x;
        } else if (ball_x_pos > paddle_x_pos && fabs(delta_x) < paddle_height) {
            delta_x = delta_x;
        }

        if (fabs(delta_y) < paddle_height) {
            delta_y = 0;
        }

        ball_x_pos += delta_x;
        ball_y_pos += delta_y;

        if (ball_y_pos < 0) {
            delta_y = -delta_y;
        } else if (ball_y_pos > height) {
            delta_y = -delta_y;
        }

        if (fabs(ball_x_pos - paddle_x_pos) < ball_radius) {
            if (ball_y_pos <= paddle_y_pos + paddle_height) {
                delta_x = -delta_x;
            } else if (ball_y_pos >= paddle_y_pos - paddle_height) {
                delta_x = delta_x;
            }
        }

        if (ball_x_pos > width - ball_radius) {
            score_a++;
            ball_x_pos = width - ball_radius;
            ball_y_pos = height / 2;
        } else if (ball_x_pos < 0) {
            score_b++;
            ball_x_pos = 0;
            ball_y_pos = height / 2;
        }

        if (score_a == win_condition || score_b == win_condition) {
            break;
        }

        player_a_speed = (rand() % 10) + 1;
        player_b_speed = (rand() % 10) + 1;

        x_pos += player_a_speed;
        y_pos += player_a_speed;
        x_pos = (x_pos > width)? (width - 1) : (x_pos);
        y_pos = (y_pos > height)? (height - 1) : (y_pos);

        x_pos += player_b_speed;
        y_pos += player_b_speed;
        x_pos = (x_pos > width)? (width - 1) : (x_pos);
        y_pos = (y_pos > height)? (height - 1) : (y_pos);

        if (ball_y_pos <= 0) {
            player_a_speed = -player_a_speed;
        } else if (ball_y_pos >= height) {
            player_a_speed = -player_a_speed;
        }

        if (ball_y_pos <= 0) {
            player_b_speed = -player_b_speed;
        } else if (ball_y_pos >= height) {
            player_b_speed = -player_b_speed;
        }

        printf("x_pos: %d, y_pos: %d, ball_x_pos: %d, ball_y_pos: %d\n", x_pos, y_pos, ball_x_pos, ball_y_pos);
    }

    return 0;
}