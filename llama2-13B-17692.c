//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.8
#define WALL_HEIGHT 10

typedef struct {
    float x;
    float y;
} Point;

typedef struct {
    Point position;
    Point velocity;
} Object;

Object ball;
Object paddle;

void update_ball(void) {
    float new_y = ball.position.y + ball.velocity.y;
    if (new_y > WALL_HEIGHT) {
        ball.velocity.y = -ball.velocity.y;
    }
    ball.position.y = new_y;
}

void update_paddle(void) {
    float new_y = paddle.position.y + paddle.velocity.y;
    if (new_y > WALL_HEIGHT) {
        paddle.velocity.y = -paddle.velocity.y;
    }
    paddle.position.y = new_y;
}

void handle_collision(void) {
    if (ball.position.x < paddle.position.x && ball.position.y == paddle.position.y) {
        paddle.velocity.y = -paddle.velocity.y;
    }
}

int main(void) {
    ball.position.x = 50;
    ball.position.y = 50;
    ball.velocity.x = 2;
    ball.velocity.y = 2;

    paddle.position.x = 100;
    paddle.position.y = 50;
    paddle.velocity.x = 1;
    paddle.velocity.y = 1;

    while (1) {
        update_ball();
        update_paddle();
        handle_collision();

        printf("Ball position: (%f, %f)\n", ball.position.x, ball.position.y);
        printf("Paddle position: (%f, %f)\n", paddle.position.x, paddle.position.y);

        if (ball.position.y < WALL_HEIGHT) {
            break;
        }
    }

    return 0;
}