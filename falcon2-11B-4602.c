//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define BALL_RADIUS 10
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define PADDLE_SPEED 5

typedef struct {
    int x;
    int y;
    int vx;
    int vy;
} ball_t;

typedef struct {
    int x;
    int y;
    int vx;
    int vy;
} paddle_t;

ball_t ball;
paddle_t paddle;

void init_game() {
    srand(time(NULL));

    ball.x = SCREEN_WIDTH / 2 - BALL_RADIUS;
    ball.y = SCREEN_HEIGHT / 2 - BALL_RADIUS;
    ball.vx = rand() % 2 - 1;
    ball.vy = rand() % 2 - 1;

    paddle.x = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = SCREEN_HEIGHT - PADDLE_HEIGHT - 10;
    paddle.vx = 0;
    paddle.vy = 0;
}

void update_game() {
    int dx, dy;

    if (ball.vx!= 0) {
        dx = ball.vx * 0.9;
        dy = ball.vy;
    } else if (ball.vy!= 0) {
        dx = ball.vy * 0.9;
        dy = -ball.vx;
    } else {
        dx = 0;
        dy = 0;
    }

    ball.x += dx;
    ball.y += dy;

    if (ball.x < 0 || ball.x > SCREEN_WIDTH || ball.y < 0 || ball.y > SCREEN_HEIGHT) {
        ball.vx = -ball.vx;
        ball.vy = -ball.vy;
    }

    if (ball.x > paddle.x && ball.x < paddle.x + PADDLE_WIDTH && ball.y < paddle.y + PADDLE_HEIGHT) {
        if (ball.vy > 0) {
            ball.vy -= 1;
        } else if (ball.vy < 0) {
            ball.vy += 1;
        }
    }

    if (ball.y < 0 || ball.y > SCREEN_HEIGHT) {
        exit(0);
    }
}

void draw_game() {
    printf("\x1B[2J"); // Clear the screen
    printf("\x1B[H"); // Move the cursor to the top left corner

    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            if (x == ball.x && y == ball.y) {
                printf("\x1B[30m"); // Print a yellow dot
            } else if (x == paddle.x && y == paddle.y) {
                printf("\x1B[32m"); // Print a green paddle
            } else if (x < paddle.x + PADDLE_WIDTH && y < paddle.y + PADDLE_HEIGHT) {
                printf("\x1B[33m"); // Print a red line
            } else {
                printf("\x1B[39m"); // Print a white background
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_game();

    while (1) {
        update_game();
        draw_game();
        printf("\n");
    }

    return 0;
}