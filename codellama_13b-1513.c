//Code Llama-13B DATASET v1.0 Category: Breakout Game Clone ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define BLOCK_SIZE 10
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 1
#define BALL_SIZE 5
#define PADDLE_X 30
#define PADDLE_Y 10
#define BALL_X 40
#define BALL_Y 10
#define BALL_VX 2
#define BALL_VY 2
#define BLOCKS_X 10
#define BLOCKS_Y 10

typedef struct {
    int x;
    int y;
    int size;
} block_t;

typedef struct {
    int x;
    int y;
    int size;
} paddle_t;

typedef struct {
    int x;
    int y;
    int size;
    int vx;
    int vy;
} ball_t;

void init_blocks(block_t blocks[BLOCKS_X][BLOCKS_Y]) {
    for (int i = 0; i < BLOCKS_X; i++) {
        for (int j = 0; j < BLOCKS_Y; j++) {
            blocks[i][j].x = i * BLOCK_SIZE;
            blocks[i][j].y = j * BLOCK_SIZE;
            blocks[i][j].size = BLOCK_SIZE;
        }
    }
}

void draw_blocks(block_t blocks[BLOCKS_X][BLOCKS_Y]) {
    for (int i = 0; i < BLOCKS_X; i++) {
        for (int j = 0; j < BLOCKS_Y; j++) {
            printf("%d ", blocks[i][j].x);
            printf("%d ", blocks[i][j].y);
            printf("%d\n", blocks[i][j].size);
        }
    }
}

void init_paddle(paddle_t* paddle) {
    paddle->x = PADDLE_X;
    paddle->y = PADDLE_Y;
    paddle->size = PADDLE_WIDTH;
}

void draw_paddle(paddle_t* paddle) {
    printf("%d ", paddle->x);
    printf("%d ", paddle->y);
    printf("%d\n", paddle->size);
}

void init_ball(ball_t* ball) {
    ball->x = BALL_X;
    ball->y = BALL_Y;
    ball->size = BALL_SIZE;
    ball->vx = BALL_VX;
    ball->vy = BALL_VY;
}

void draw_ball(ball_t* ball) {
    printf("%d ", ball->x);
    printf("%d ", ball->y);
    printf("%d\n", ball->size);
}

void update_ball(ball_t* ball) {
    ball->x += ball->vx;
    ball->y += ball->vy;
}

void update_paddle(paddle_t* paddle) {
    paddle->x += PADDLE_WIDTH / 2;
}

void check_collisions(ball_t* ball, paddle_t* paddle, block_t blocks[BLOCKS_X][BLOCKS_Y]) {
    if (ball->x < 0 || ball->x > WIDTH - ball->size) {
        ball->vx = -ball->vx;
    }
    if (ball->y < 0 || ball->y > HEIGHT - ball->size) {
        ball->vy = -ball->vy;
    }
    if (ball->y + ball->size >= paddle->y && ball->y <= paddle->y + paddle->size) {
        if (ball->x + ball->size >= paddle->x && ball->x <= paddle->x + paddle->size) {
            ball->vx = -ball->vx;
        }
    }
    for (int i = 0; i < BLOCKS_X; i++) {
        for (int j = 0; j < BLOCKS_Y; j++) {
            if (ball->x + ball->size >= blocks[i][j].x && ball->x <= blocks[i][j].x + blocks[i][j].size) {
                if (ball->y + ball->size >= blocks[i][j].y && ball->y <= blocks[i][j].y + blocks[i][j].size) {
                    blocks[i][j].x = -1;
                    blocks[i][j].y = -1;
                    blocks[i][j].size = 0;
                }
            }
        }
    }
}

void check_game_over(block_t blocks[BLOCKS_X][BLOCKS_Y]) {
    for (int i = 0; i < BLOCKS_X; i++) {
        for (int j = 0; j < BLOCKS_Y; j++) {
            if (blocks[i][j].x == -1 && blocks[i][j].y == -1 && blocks[i][j].size == 0) {
                return;
            }
        }
    }
    printf("GAME OVER\n");
    exit(0);
}

int main() {
    srand(time(NULL));

    block_t blocks[BLOCKS_X][BLOCKS_Y];
    init_blocks(blocks);

    paddle_t paddle;
    init_paddle(&paddle);

    ball_t ball;
    init_ball(&ball);

    while (1) {
        update_ball(&ball);
        update_paddle(&paddle);
        check_collisions(&ball, &paddle, blocks);
        check_game_over(blocks);
        draw_ball(&ball);
        draw_paddle(&paddle);
        draw_blocks(blocks);
        printf("\n");
    }

    return 0;
}