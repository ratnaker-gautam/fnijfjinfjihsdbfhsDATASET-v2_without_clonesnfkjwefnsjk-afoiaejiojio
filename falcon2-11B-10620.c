//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define BALL_SPEED 5
#define PADDLE_SPEED 1

typedef struct {
    int x;
    int y;
    int vx;
    int vy;
} Ball;

typedef struct {
    int x;
    int y;
    int vx;
    int vy;
} Paddle;

int main() {
    Ball ball;
    Paddle player_paddle;
    Paddle ai_paddle;

    ball.x = 100;
    ball.y = 200;
    ball.vx = BALL_SPEED;
    ball.vy = BALL_SPEED;

    player_paddle.x = 50;
    player_paddle.y = 50;
    player_paddle.vx = PADDLE_SPEED;
    player_paddle.vy = 0;

    ai_paddle.x = 100;
    ai_paddle.y = 150;
    ai_paddle.vx = PADDLE_SPEED;
    ai_paddle.vy = 0;

    int score = 0;

    while (1) {
        printf("Ball X: %d\n", ball.x);
        printf("Ball Y: %d\n", ball.y);
        printf("Player Paddle X: %d\n", player_paddle.x);
        printf("Player Paddle Y: %d\n", player_paddle.y);
        printf("AI Paddle X: %d\n", ai_paddle.x);
        printf("AI Paddle Y: %d\n", ai_paddle.y);

        if (ball.x + ball.vx <= 0 || ball.x + ball.vx + ball.vy >= 400) {
            ball.vx = -ball.vx;
        }

        if (ball.y + ball.vy <= 0 || ball.y + ball.vy + ball.vx >= 400) {
            ball.vy = -ball.vy;
        }

        if (ball.x >= player_paddle.x && ball.x <= player_paddle.x + player_paddle.vx) {
            ball.vy = -ball.vy;
        }

        if (ball.y >= ai_paddle.y && ball.y <= ai_paddle.y + ai_paddle.vx) {
            ball.vy = -ball.vy;
        }

        if (ball.y >= 400) {
            score++;
            ball.vy = -ball.vy;
            ball.vx = BALL_SPEED;
            printf("Player scored! Score: %d\n", score);
        }

        if (ball.x >= 400) {
            score++;
            ball.vy = -ball.vy;
            ball.vx = BALL_SPEED;
            printf("AI scored! Score: %d\n", score);
        }

        player_paddle.x += player_paddle.vx;
        player_paddle.y += player_paddle.vy;

        ai_paddle.x += ai_paddle.vx;
        ai_paddle.y += ai_paddle.vy;

        if (player_paddle.x <= 0) {
            player_paddle.x = 0;
            player_paddle.vx = 0;
        }

        if (player_paddle.x + player_paddle.vx >= 400) {
            player_paddle.x = 400;
            player_paddle.vx = 0;
        }

        if (ai_paddle.x <= 0) {
            ai_paddle.x = 0;
            ai_paddle.vx = 0;
        }

        if (ai_paddle.x + ai_paddle.vx >= 400) {
            ai_paddle.x = 400;
            ai_paddle.vx = 0;
        }

        sleep(0.1);
    }

    return 0;
}