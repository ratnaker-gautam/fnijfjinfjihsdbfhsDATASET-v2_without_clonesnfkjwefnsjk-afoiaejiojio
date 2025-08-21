//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    // Initializing the game
    srand(time(NULL));
    int width = 800, height = 600, ball_radius = 8;
    int paddle_width = 20, paddle_height = 100;
    int paddle_top = 100, paddle_bottom = height - paddle_height - 10;
    int ball_x = width / 2, ball_y = height / 2;
    int score_a = 0, score_b = 0;
    int paddle_a_x = width / 2 - paddle_width / 2, paddle_a_y = paddle_top;
    int paddle_b_x = width / 2 - paddle_width / 2, paddle_b_y = paddle_bottom;
    int speed = 5;

    // Drawing the game
    printf("Pong with AI opponent\n");
    printf("Press q to quit\n");
    printf("Press a or d to move paddle 1\n");
    printf("Press j or l to move paddle 2\n");
    printf("Press space to start the ball\n");
    printf("\n");

    // Loop until the user quits
    while (1) {
        // Drawing the background
        printf(" _    _            _      _     _  \n");
        printf("| |  (_)  ___ ___  _| | ___| |_ | | \n");
        printf("| | | |_ _ / _ (_) | |/ / | _|| | |\n");
        printf("| | | | || || || | |'/| | || | |\n");
        printf("|_| |_| ||_||_|_|_|_|_||_|\_| |_|_|\n");
        printf("\n");

        // Checking for quit
        if (getchar() == 'q') {
            break;
        }

        // Moving paddles
        if (getchar() == 'a') {
            paddle_a_x -= 10;
            paddle_a_y += 5;
        } else if (getchar() == 'd') {
            paddle_a_x += 10;
            paddle_a_y -= 5;
        }
        if (getchar() == 'j') {
            paddle_b_x -= 10;
            paddle_b_y += 5;
        } else if (getchar() == 'l') {
            paddle_b_x += 10;
            paddle_b_y -= 5;
        }

        // Moving ball
        if (ball_y > paddle_a_y && ball_x < paddle_a_x && ball_x > paddle_a_x - ball_radius && ball_y < paddle_a_y + paddle_height) {
            ball_x = paddle_a_x - ball_radius;
            ball_y = paddle_a_y;
            speed *= -1;
        }
        if (ball_y > paddle_b_y && ball_x < paddle_b_x && ball_x > paddle_b_x - ball_radius && ball_y < paddle_b_y + paddle_height) {
            ball_x = paddle_b_x - ball_radius;
            ball_y = paddle_b_y;
            speed *= -1;
        }
        if (ball_y > height - ball_radius || ball_y < 0) {
            speed *= -1;
        }
        if (ball_x > width - ball_radius || ball_x < 0) {
            speed *= -1;
        }
        ball_x += speed;
        ball_y += speed;

        // Drawing the ball
        printf("%2d ", ball_x);
        printf("%2d ", ball_y);

        // Drawing the paddles
        printf("|_| ");
        printf("%2d ", paddle_a_y);
        printf("|_| ");
        printf("%2d ", paddle_b_y);

        // Checking for collision
        if (ball_x > width - ball_radius || ball_x < 0 || ball_y > height - ball_radius || ball_y < 0) {
            speed *= -1;
            ball_x = width / 2;
            ball_y = height / 2;
            score_a += 1;
            printf("AI wins!\n");
            break;
        }
        if (ball_y > paddle_a_y && ball_x < paddle_a_x && ball_x > paddle_a_x - ball_radius && ball_y < paddle_a_y + paddle_height) {
            speed *= -1;
            ball_x = paddle_a_x - ball_radius;
            ball_y = paddle_a_y;
            score_b += 1;
            printf("Player 1 wins!\n");
            break;
        }
        if (ball_y > paddle_b_y && ball_x < paddle_b_x && ball_x > paddle_b_x - ball_radius && ball_y < paddle_b_y + paddle_height) {
            speed *= -1;
            ball_x = paddle_b_x - ball_radius;
            ball_y = paddle_b_y;
            score_a += 1;
            printf("AI wins!\n");
            break;
        }
    }

    return 0;
}