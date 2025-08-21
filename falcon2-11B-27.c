//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int score1 = 0, score2 = 0;
    int ball_x = 50, ball_y = 50;
    int paddle1_x = 20, paddle1_y = 100;
    int paddle2_x = 100, paddle2_y = 100;

    while (1) {
        printf("Press any key to start the game\n");
        getchar();

        // initialize ball position and speed
        srand(time(NULL));
        ball_x = rand() % (100 - 50) + 50;
        ball_y = rand() % (100 - 50) + 50;
        int ball_speed_x = rand() % 2 - 1;
        int ball_speed_y = rand() % 2 - 1;

        // initialize paddles
        printf("Player 1: Press SPACE to move left paddle\n");
        printf("Player 2: Press 'a' to move left paddle\n");
        printf("Player 1: Press RIGHT ARROW to move right paddle\n");
        printf("Player 2: Press 'd' to move right paddle\n");

        while (1) {
            printf("Score: %d - %d\n", score1, score2);

            // move ball
            if (ball_x >= 100 || ball_x < 0 || ball_y >= 100 || ball_y < 0) {
                ball_speed_x = -ball_speed_x;
                ball_speed_y = -ball_speed_y;
            }
            ball_x += ball_speed_x;
            ball_y += ball_speed_y;

            // move paddles
            if (score1 == 1) {
                if (paddle1_x < 0 || paddle1_x > 100 || paddle1_y < 0 || paddle1_y > 100) {
                    paddle1_x = 20;
                }
                if (paddle1_y == 100) {
                    paddle1_y = 20;
                }
                if (paddle2_y == 100) {
                    paddle2_y = 20;
                }
            }
            if (score2 == 1) {
                if (paddle2_x < 0 || paddle2_x > 100 || paddle2_y < 0 || paddle2_y > 100) {
                    paddle2_x = 100;
                }
                if (paddle1_y == 100) {
                    paddle1_y = 100;
                }
                if (paddle2_y == 100) {
                    paddle2_y = 20;
                }
            }

            // check for collision
            if (ball_x == paddle1_x && ball_y <= paddle1_y && ball_y >= paddle1_y - 10) {
                ball_speed_x = -ball_speed_x;
                ball_speed_y = -ball_speed_y;
                score1++;
            }
            if (ball_x == paddle2_x && ball_y <= paddle2_y && ball_y >= paddle2_y - 10) {
                ball_speed_x = -ball_speed_x;
                ball_speed_y = -ball_speed_y;
                score2++;
            }

            // move ball
            if (ball_y == 100) {
                ball_speed_y = -ball_speed_y;
            }
            if (ball_y == 0) {
                ball_speed_y = -ball_speed_y;
            }

            // draw
            printf("Ball x: %d\n", ball_x);
            printf("Ball y: %d\n", ball_y);
            printf("Paddle 1 x: %d\n", paddle1_x);
            printf("Paddle 1 y: %d\n", paddle1_y);
            printf("Paddle 2 x: %d\n", paddle2_x);
            printf("Paddle 2 y: %d\n", paddle2_y);
        }
    }
    return 0;
}