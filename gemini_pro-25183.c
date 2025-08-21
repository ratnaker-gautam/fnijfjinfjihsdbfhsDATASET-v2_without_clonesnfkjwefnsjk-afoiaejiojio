//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 24
#define BALL_SPEED 4
#define PADDLE_SPEED 3
#define BRICK_WIDTH 8
#define BRICK_HEIGHT 2
#define NUM_BRICKS 24

struct point {
    int x, y;
};

struct brick {
    struct point pos;
    int hit;
};

struct paddle {
    struct point pos;
    int dir;
};

struct ball {
    struct point pos;
    struct point vel;
};

int bricks[NUM_BRICKS];

void draw_screen(struct paddle *paddle, struct ball *ball) {
    int i;

    printf("\033[2J");
    printf("\033[H");

    for (i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("#");
            } else if (j == 0 || j == WIDTH - 1) {
                printf("|");
            } else if (i == paddle->pos.y && j >= paddle->pos.x && j <= paddle->pos.x + 4) {
                printf("=");
            } else if (i == ball->pos.y && j == ball->pos.x) {
                printf("o");
            } else if (i >= 1 && i <= 5) {
                int index = (i - 1) * 10 + j - 1;
                if (bricks[index] == 1) {
                    printf("#");
                } else {
                    printf(" ");
                }
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void update_paddle(struct paddle *paddle) {
    if (paddle->dir == 1) {
        if (paddle->pos.x > 0) {
            paddle->pos.x--;
        }
    } else if (paddle->dir == -1) {
        if (paddle->pos.x < WIDTH - 5) {
            paddle->pos.x++;
        }
    }
}

void update_ball(struct ball *ball, struct paddle *paddle) {
    int new_x = ball->pos.x + ball->vel.x;
    int new_y = ball->pos.y + ball->vel.y;

    if (new_x == 0 || new_x == WIDTH - 1) {
        ball->vel.x = -ball->vel.x;
    }

    if (new_y == 0) {
        ball->vel.y = -ball->vel.y;
    } else if (new_y == HEIGHT - 1) {
        printf("Game Over!\n");
        exit(0);
    }

    if (new_y == paddle->pos.y && new_x >= paddle->pos.x && new_x <= paddle->pos.x + 4) {
        ball->vel.y = -ball->vel.y;
    }

    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i] == 1) {
            int brick_x = i % 10;
            int brick_y = i / 10;

            if (new_x >= brick_x * BRICK_WIDTH && new_x <= brick_x * BRICK_WIDTH + BRICK_WIDTH &&
                new_y >= brick_y * BRICK_HEIGHT + 1 && new_y <= brick_y * BRICK_HEIGHT + BRICK_HEIGHT) {
                bricks[i] = 0;
                ball->vel.y = -ball->vel.y;
            }
        }
    }

    ball->pos.x = new_x;
    ball->pos.y = new_y;
}

int main() {
    struct paddle paddle = {.pos = {WIDTH / 2 - 2, HEIGHT - 2}, .dir = 0};
    struct ball ball = {.pos = {WIDTH / 2, HEIGHT / 2}, .vel = {-BALL_SPEED, -BALL_SPEED}};

    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i] = 1;
    }

    while (1) {
        char c = getchar();

        if (c == 'a') {
            paddle.dir = -1;
        } else if (c == 'd') {
            paddle.dir = 1;
        } else {
            paddle.dir = 0;
        }

        update_paddle(&paddle);
        update_ball(&ball, &paddle);
        draw_screen(&paddle, &ball);
        usleep(100000);
    }

    return 0;
}