//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8
#define WALL_THICKNESS 0.1
#define BOX_SIZE 5
#define BALL_RADIUS 0.5
#define PADDLE_WIDTH 0.2
#define PADDLE_HEIGHT 0.4

typedef struct {
    float x;
    float y;
} Vector;

typedef struct {
    float x;
    float y;
    float z;
} Ball;

typedef struct {
    float x;
    float y;
    float width;
    float height;
} Paddle;

Ball ball;
Paddle paddle;

void update_ball(void) {
    ball.x += ball.y * GRAVITY;
    ball.y -= GRAVITY;
    if (ball.y < 0) {
        ball.y = 0;
        ball.x = (float)(rand() % BOX_SIZE) / BOX_SIZE;
    }
    if (ball.x < 0) {
        ball.x = 0;
        ball.y = (float)(rand() % BOX_SIZE) / BOX_SIZE;
    }
}

void update_paddle(void) {
    paddle.x += paddle.y * GRAVITY;
    paddle.y -= GRAVITY;
    if (paddle.y < 0) {
        paddle.y = 0;
        paddle.x = (float)(rand() % BOX_SIZE) / BOX_SIZE;
    }
}

void draw_ball(void) {
    printf("{%.2f,%.2f}", ball.x, ball.y);
}

void draw_paddle(void) {
    printf("{%.2f,%.2f}", paddle.x, paddle.y);
}

void collision_detection(void) {
    if (ball.x < WALL_THICKNESS && ball.x + BALL_RADIUS > WALL_THICKNESS) {
        ball.y = (float)(rand() % BOX_SIZE) / BOX_SIZE;
        ball.x = WALL_THICKNESS - BALL_RADIUS;
    }
    if (ball.y < WALL_THICKNESS && ball.y + BALL_RADIUS > WALL_THICKNESS) {
        ball.x = (float)(rand() % BOX_SIZE) / BOX_SIZE;
        ball.y = WALL_THICKNESS - BALL_RADIUS;
    }
    if (paddle.x < WALL_THICKNESS && paddle.x + PADDLE_WIDTH > WALL_THICKNESS) {
        paddle.y = (float)(rand() % BOX_SIZE) / BOX_SIZE;
        paddle.x = WALL_THICKNESS - PADDLE_WIDTH;
    }
}

int main(void) {
    srand(time(NULL));

    ball.x = (float)(rand() % BOX_SIZE) / BOX_SIZE;
    ball.y = (float)(rand() % BOX_SIZE) / BOX_SIZE;

    paddle.x = (float)(rand() % BOX_SIZE) / BOX_SIZE;
    paddle.y = (float)(rand() % BOX_SIZE) / BOX_SIZE;

    while (1) {
        update_ball();
        update_paddle();
        collision_detection();
        draw_ball();
        draw_paddle();
        printf("\n");
    }

    return 0;
}