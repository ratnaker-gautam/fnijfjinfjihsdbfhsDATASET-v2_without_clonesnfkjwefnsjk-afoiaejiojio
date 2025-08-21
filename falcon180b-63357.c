//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 80

void init();
void draw();
void move();
void spawn();
void check_collision();
void game_over();

int score = 0;
int lives = 3;
int level = 1;

char board[ROWS][COLS];
int ball_x, ball_y, ball_dx, ball_dy;
int paddle_x, paddle_y, paddle_width, paddle_height;

int main() {
    srand(time(NULL));
    init();

    while (lives > 0) {
        draw();
        move();
        check_collision();
    }

    game_over();

    return 0;
}

void init() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = '#';
        }
    }

    ball_x = COLS / 2;
    ball_y = ROWS - 2;
    ball_dx = 3;
    ball_dy = -3;

    paddle_x = COLS / 2 - 5;
    paddle_y = ROWS - 3;
    paddle_width = 10;
    paddle_height = 3;
}

void draw() {
    system("clear");

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }

    printf("Score: %d\n", score);
    printf("Lives: %d\n", lives);
    printf("Level: %d\n", level);
}

void move() {
    if (ball_x + ball_dx >= COLS - 1 || ball_x + ball_dx <= 0) {
        ball_dx = -ball_dx;
    }

    if (ball_y + ball_dy >= ROWS - 1) {
        game_over();
        return;
    }

    ball_x += ball_dx;
    ball_y += ball_dy;
}

void spawn() {
    ball_x = COLS / 2;
    ball_y = ROWS - 2;
    ball_dx = 3;
    ball_dy = -3;
}

void check_collision() {
    if (ball_y == ROWS - 1) {
        game_over();
        return;
    }

    if (ball_x + ball_dx >= COLS - 1 || ball_x + ball_dx <= 0) {
        ball_dx = -ball_dx;
    }

    if (ball_y + ball_dy >= ROWS - 1) {
        ball_dy = -ball_dy;
    }

    if (ball_x >= paddle_x && ball_x <= paddle_x + paddle_width) {
        ball_dy = -ball_dy;
    }

    if (ball_y + ball_dy >= paddle_y && ball_y + ball_dy <= paddle_y + paddle_height) {
        ball_dy = -ball_dy;
    }
}

void game_over() {
    printf("Game Over!\n");
    exit(0);
}