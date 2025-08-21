//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

const int PADDLE_LENGTH = 10;
const int PADDLE_WIDTH = 5;
const int PADDLE_VELOCITY = 5;
const int PADDLE_MOVE_VELOCITY = 1;
const int PADDLE_MOVE_TIME = 100;
const int PADDLE_MAX_MOVE_VELOCITY = 2;
const int BALL_VELOCITY = 3;
const int BALL_DIRECTION = 1;
const int BALL_SIZE = 5;
const int BALL_MAX_SPEED = 6;
const int BALL_REVERSE_SPEED = -6;
const int BALL_START_X = 50;
const int BALL_START_Y = 50;

typedef struct Paddle {
    int x;
    int y;
    int width;
    int height;
    int velocity;
    int move_velocity;
    int move_time;
    int max_move_velocity;
} Paddle;

typedef struct Ball {
    int x;
    int y;
    int size;
    int velocity;
    int direction;
    int max_speed;
    int reverse_speed;
    int start_x;
    int start_y;
} Ball;

void draw_paddle(Paddle paddle, int x, int y) {
    printf("%d%c%d%c%d%c%d%c%d", x, '|', y, '|', x, '-', y, '-', x);
}

void draw_ball(Ball ball, int x, int y) {
    printf("%d%c%d%c%d", x, '|', y, '|', ball.size);
}

int main() {
    srand(time(NULL));

    Paddle player_paddle = {
       .x = 50,
       .y = 50,
       .width = PADDLE_LENGTH,
       .height = PADDLE_WIDTH,
       .velocity = 0,
       .move_velocity = PADDLE_MOVE_VELOCITY,
       .move_time = PADDLE_MOVE_TIME,
       .max_move_velocity = PADDLE_MAX_MOVE_VELOCITY,
    };

    Ball ball = {
       .x = BALL_START_X,
       .y = BALL_START_Y,
       .size = BALL_SIZE,
       .velocity = BALL_VELOCITY,
       .direction = BALL_DIRECTION,
       .max_speed = BALL_MAX_SPEED,
       .reverse_speed = BALL_REVERSE_SPEED,
       .start_x = BALL_START_X,
       .start_y = BALL_START_Y,
    };

    int paddle_move_x = 0;
    int paddle_move_y = 0;
    int ball_move_x = 0;
    int ball_move_y = 0;

    while (1) {
        printf("\033[H\033[2J");

        draw_paddle(player_paddle, player_paddle.x, player_paddle.y);
        draw_ball(ball, ball.x, ball.y);

        if (ball.y < player_paddle.y + player_paddle.height && ball.y > player_paddle.y) {
            ball.velocity = BALL_REVERSE_SPEED;
            ball_move_x = ball.velocity * ball.direction;
            ball_move_y = ball.velocity * ball.direction;
        } else {
            ball_move_x = ball.velocity * ball.direction;
            ball_move_y = ball.velocity * ball.direction;
        }

        if (ball.x <= 0 || ball.x >= 80) {
            ball.velocity = BALL_REVERSE_SPEED;
            ball_move_x = ball.velocity * ball.direction;
            ball_move_y = ball.velocity * ball.direction;
        }

        if (ball.y + ball.size >= 80) {
            ball.velocity = BALL_REVERSE_SPEED;
            ball_move_x = ball.velocity * ball.direction;
            ball_move_y = ball.velocity * ball.direction;
        }

        if (ball.y <= 0) {
            ball.velocity = BALL_REVERSE_SPEED;
            ball_move_x = ball.velocity * ball.direction;
            ball_move_y = ball.velocity * ball.direction;
        }

        if (player_paddle.y + player_paddle.height >= 80) {
            player_paddle.y = 50;
        } else if (player_paddle.y <= 0) {
            player_paddle.y = 50;
        } else if (paddle_move_x < 0) {
            paddle_move_x = player_paddle.max_move_velocity;
        } else if (paddle_move_x > 0) {
            paddle_move_x = -player_paddle.max_move_velocity;
        } else if (paddle_move_y < 0) {
            paddle_move_y = player_paddle.max_move_velocity;
        } else if (paddle_move_y > 0) {
            paddle_move_y = -player_paddle.max_move_velocity;
        }

        if (paddle_move_x!= 0) {
            player_paddle.x += paddle_move_x;
        }

        if (paddle_move_y!= 0) {
            player_paddle.y += paddle_move_y;
        }

        ball.x += ball_move_x;
        ball.y += ball_move_y;

        printf("\n");

        usleep(100000);
    }

    return 0;
}