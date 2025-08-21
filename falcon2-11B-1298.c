//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define SPEED 2

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

Ball ball;
Paddle left_paddle, right_paddle;

void init_game() {
    srand(time(NULL));
    ball.x = WIDTH / 2 - 10;
    ball.y = HEIGHT / 2;
    left_paddle.x = 10;
    left_paddle.y = HEIGHT / 2;
    right_paddle.x = WIDTH - 10;
    right_paddle.y = HEIGHT / 2;
}

void move_paddle(Paddle *paddle, int key) {
    switch (key) {
        case 'w':
            paddle->y -= SPEED;
            break;
        case's':
            paddle->y += SPEED;
            break;
        default:
            break;
    }
}

void draw_game() {
    printf("   1234567890\n");
    printf("   QWERTYUIOP\n");
    printf("  ASDFGHJKL;\n");
    printf(" ZXCVBNM<>?\n");
    printf(" 567890123456\n");
    printf("  QWERTYUIOP\n");
    printf("  ASDFGHJKL;\n");
    printf(" ZXCVBNM<>?\n");
}

void update_ball() {
    if (ball.x <= 0) {
        ball.x = WIDTH;
    } else if (ball.x >= WIDTH) {
        ball.x = 0;
    } else if (ball.y <= 0) {
        ball.y = HEIGHT;
    } else if (ball.y >= HEIGHT) {
        ball.y = 0;
    } else if (ball.x > right_paddle.x && ball.x < right_paddle.x + 10) {
        if (ball.y < right_paddle.y) {
            ball.x = right_paddle.x + 10;
        } else if (ball.y > right_paddle.y + 10) {
            ball.x = right_paddle.x;
        }
    } else if (ball.x < left_paddle.x && ball.x > left_paddle.x - 10) {
        if (ball.y < left_paddle.y) {
            ball.x = left_paddle.x - 10;
        } else if (ball.y > left_paddle.y + 10) {
            ball.x = left_paddle.x;
        }
    }
}

void update_paddle(Paddle *paddle) {
    paddle->x = (paddle->x - SPEED / 2) > 0? paddle->x - SPEED : paddle->x + SPEED;
    paddle->y = (paddle->y - SPEED / 2) > 0? paddle->y - SPEED : paddle->y + SPEED;
}

int main() {
    srand(time(NULL));
    init_game();

    while (1) {
        draw_game();
        update_ball();
        update_paddle(&left_paddle);
        update_paddle(&right_paddle);
        move_paddle(&left_paddle, 'w');
        move_paddle(&right_paddle,'s');
        printf("%d\n", ball.y);
    }

    return 0;
}