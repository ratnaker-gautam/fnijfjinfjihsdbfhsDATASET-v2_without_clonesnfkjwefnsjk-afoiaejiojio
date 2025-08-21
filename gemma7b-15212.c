//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 5

#define LEFT_PADDLE_X 0
#define RIGHT_PADDLE_X 1024

#define BALL_X 512
#define BALL_Y 256

#define PADDLE_HEIGHT 80

#define BALL_SPEED_X 2
#define BALL_SPEED_Y 1

#define AI_PADDLE_SPEED_X 2

void draw_paddle(int side, int y) {
    for (int x = side * 2; x < side * 12; x++) {
        printf("=");
    }
    printf("\n");
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        printf("|");
    }
    printf("\n");
}

void draw_ball(int x, int y) {
    printf("O");
    printf("(");
    printf("%d, %d)", x, y);
    printf(")");
    printf("\n");
}

int main() {
    srand(time(NULL));

    int side = 0;
    int ball_x = BALL_X;
    int ball_y = BALL_Y;
    int paddle_x = LEFT_PADDLE_X;
    int paddle_y = 256 - PADDLE_HEIGHT;

    int ai_paddle_x = RIGHT_PADDLE_X;
    int ai_paddle_y = 256 - PADDLE_HEIGHT;

    int direction = 1;
    int ai_direction = 1;

    while (1) {
        draw_paddle(side, paddle_y);
        draw_paddle(side, ai_paddle_y);
        draw_ball(ball_x, ball_y);

        if (ball_x + BALL_SPEED_X * direction > RIGHT_PADDLE_X) {
            direction = -1;
            ball_x = RIGHT_PADDLE_X - 1;
        } else if (ball_x + BALL_SPEED_X * direction < LEFT_PADDLE_X) {
            direction = 1;
            ball_x = LEFT_PADDLE_X + 1;
        }

        if (ball_y + BALL_SPEED_Y * direction > 256 - PADDLE_HEIGHT) {
            direction = -1;
            ball_y = 256 - PADDLE_HEIGHT - 1;
        } else if (ball_y + BALL_SPEED_Y * direction < 0) {
            direction = 1;
            ball_y = 0;
        }

        ai_paddle_y += AI_PADDLE_SPEED_X * direction;

        if (ai_paddle_y > paddle_y) {
            ai_direction = -1;
        } else if (ai_paddle_y < paddle_y) {
            ai_direction = 1;
        }

        paddle_y += direction;
        ball_x += BALL_SPEED_X * direction;
        ball_y += BALL_SPEED_Y * direction;

        if (ball_x == paddle_x && ball_y == paddle_y) {
            printf("Game Over!\n");
            break;
        }

        sleep(0.05);
    }

    return 0;
}