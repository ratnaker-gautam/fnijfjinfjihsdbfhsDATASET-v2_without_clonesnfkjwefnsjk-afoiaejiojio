//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PADDLE_SPEED 10
#define MIN_PADDLE_SPEED -10
#define MAX_BALL_SPEED 10
#define MIN_BALL_SPEED -10
#define WIDTH 800
#define HEIGHT 600

int main(void) {
    int paddle_x, paddle_y, ball_x, ball_y, score1, score2;
    srand(time(0));

    for (int i = 0; i < 2; i++) {
        printf("Player %d, press any key to start...\n", i + 1);
        getchar();
    }

    while (1) {
        // Draw background
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                if (x > 10 && x < 790 && y > 10 && y < 590) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Update ball
        if (ball_x >= WIDTH || ball_x <= 0) {
            ball_x = (ball_x < 0)? 0 : WIDTH;
            ball_y = (rand() % 2)? -1 : 1;
        } else {
            ball_y += ball_y;
        }
        ball_x += ball_x;

        // Update paddle
        if (paddle_x <= 0 || paddle_x >= WIDTH) {
            paddle_x = (paddle_x < 0)? 0 : WIDTH;
        }
        if (paddle_y > 10 && paddle_y < 590) {
            paddle_y = (rand() % 2)? -1 : 1;
        } else {
            paddle_y += paddle_y;
        }
        paddle_x += paddle_x;

        // Move paddle
        if (paddle_y < 10 || paddle_y > 590) {
            paddle_y = 10;
        } else {
            if (paddle_x > ball_x) {
                paddle_x -= MAX_PADDLE_SPEED;
            } else if (paddle_x < ball_x) {
                paddle_x += MAX_PADDLE_SPEED;
            } else {
                paddle_x += (rand() % 2)? MAX_PADDLE_SPEED : MIN_PADDLE_SPEED;
            }
        }

        // Move ball
        if (paddle_x > ball_x) {
            ball_y += (rand() % 2)? MIN_BALL_SPEED : MAX_BALL_SPEED;
        } else if (paddle_x < ball_x) {
            ball_y += (rand() % 2)? MAX_BALL_SPEED : MIN_BALL_SPEED;
        } else {
            ball_y += (rand() % 2)? MIN_BALL_SPEED : MAX_BALL_SPEED;
        }

        // Detect collision
        if (ball_y > 590 || ball_y < 10) {
            ball_y = (rand() % 2)? -1 : 1;
        }
        if (ball_x < 0 || ball_x > WIDTH) {
            ball_x = (rand() % 2)? -1 : 1;
        }
        if (paddle_y < 10 || paddle_y > 590) {
            paddle_y = 10;
        }
        if (ball_x > paddle_x && ball_x < paddle_x + 10 && ball_y < paddle_y + 10 && ball_y > paddle_y) {
            ball_x = (rand() % 2)? -1 : 1;
        }

        // Update scores
        if (ball_y > paddle_y) {
            score2++;
        } else if (ball_y < paddle_y) {
            score1++;
        }

        // Draw scores
        printf("Score 1: %d, Score 2: %d\n", score1, score2);

        // Check for game over
        if (score1 == 5 || score2 == 5) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}