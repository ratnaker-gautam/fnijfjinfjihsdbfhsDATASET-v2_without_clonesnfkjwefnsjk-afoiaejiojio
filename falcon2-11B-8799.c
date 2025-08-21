//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PADDLE_WIDTH 15
#define PADDLE_SPEED 5
#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Rect;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Ball;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Paddle;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} AI_Paddle;

Rect paddles[2];
Rect ball;

Paddle player_paddle;
AI_Paddle AI_paddle;

void init() {
    // Initialize the game state
    for (int i = 0; i < 2; i++) {
        paddles[i].x = i * (WIDTH / 2) - (MAX_PADDLE_WIDTH / 2);
        paddles[i].y = HEIGHT / 2;
        paddles[i].width = MAX_PADDLE_WIDTH;
        paddles[i].height = MAX_PADDLE_WIDTH;
    }
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.width = 10;
    ball.height = 10;
    player_paddle.x = WIDTH / 2;
    player_paddle.y = HEIGHT / 2;
    player_paddle.width = MAX_PADDLE_WIDTH;
    player_paddle.height = MAX_PADDLE_WIDTH;
    AI_paddle.x = WIDTH / 2;
    AI_paddle.y = HEIGHT / 2;
    AI_paddle.width = MAX_PADDLE_WIDTH;
    AI_paddle.height = MAX_PADDLE_WIDTH;
}

void update() {
    // Update game state
    for (int i = 0; i < 2; i++) {
        paddles[i].y += PADDLE_SPEED;
    }
    if (ball.y <= ball.height && ball.y >= 0) {
        if (ball.x >= paddles[0].x && ball.x <= paddles[0].x + paddles[0].width) {
            ball.y -= 2;
        }
        if (ball.x >= paddles[1].x && ball.x <= paddles[1].x + paddles[1].width) {
            ball.y += 2;
        }
    } else {
        ball.y = HEIGHT / 2;
    }
    if (ball.x <= 0 || ball.x >= WIDTH) {
        ball.x = -1 * (WIDTH / 2);
        ball.y = HEIGHT / 2;
    }
}

void draw() {
    // Draw game state
    printf("P1: (%d, %d)\n", paddles[0].x, paddles[0].y);
    printf("P2: (%d, %d)\n", paddles[1].x, paddles[1].y);
    printf("Ball: (%d, %d)\n", ball.x, ball.y);
    printf("Player_paddle: (%d, %d)\n", player_paddle.x, player_paddle.y);
    printf("AI_paddle: (%d, %d)\n", AI_paddle.x, AI_paddle.y);
}

int main() {
    init();
    while (1) {
        update();
        draw();
        printf("\nPress any key to continue...");
        getchar();
    }
    return 0;
}