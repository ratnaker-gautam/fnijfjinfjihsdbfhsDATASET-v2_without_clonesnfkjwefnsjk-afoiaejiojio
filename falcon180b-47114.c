//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define BLOCK_SIZE 5

void draw_block(int row, int col, char block_color) {
    int i = 0;
    for (i = 0; i < BLOCK_SIZE; i++) {
        printf("%c", block_color);
    }
}

void draw_paddle(int paddle_pos) {
    printf("\n");
    int i = 0;
    for (i = 0; i < COLS; i++) {
        printf(" ");
    }
    printf("-");
    for (i = 0; i < paddle_pos; i++) {
        printf("-");
    }
    printf("-");
    for (i = paddle_pos + 1; i < COLS; i++) {
        printf("-");
    }
}

void draw_ball(int ball_pos) {
    printf("\n");
    int i = 0;
    for (i = 0; i < ball_pos - 1; i++) {
        printf(" ");
    }
    printf("o");
}

void draw_score(int score) {
    printf("\n");
    printf("Score: %d", score);
}

void draw_game_over(void) {
    printf("\n");
    printf("Game Over!");
}

void init_game(void) {
    srand(time(NULL));
    int rand_row = rand() % ROWS;
    int rand_col = rand() % COLS;
    int i = 0;
    for (i = 0; i < ROWS; i++) {
        printf("\n");
        int j = 0;
        for (j = 0; j < COLS; j++) {
            if (i == rand_row && j == rand_col) {
                printf("x");
            } else {
                printf("-");
            }
        }
    }
    printf("\n");
    draw_paddle(COLS / 2);
    draw_ball(COLS / 2);
}

void move_ball(void) {
    int ball_pos = COLS / 2;
    int ball_speed = 1;
    while (ball_pos >= 0 && ball_pos < COLS - 1) {
        ball_pos += ball_speed;
        draw_ball(ball_pos);
        usleep(100000);
    }
    if (ball_pos >= COLS - 1) {
        printf("\n");
        draw_ball(COLS - 1);
        printf("\n");
        printf("Game Over!");
        usleep(100000);
        exit(0);
    } else {
        printf("\n");
        draw_ball(0);
        usleep(100000);
    }
    ball_speed *= -1;
}

void move_paddle(int key) {
    int paddle_pos = COLS / 2;
    if (key == 'a' || key == 'A') {
        paddle_pos--;
    } else if (key == 'd' || key == 'D') {
        paddle_pos++;
    }
    draw_paddle(paddle_pos);
    usleep(100000);
}

int main(void) {
    init_game();
    int key = 0;
    while (key!= 27) {
        key = getchar();
        move_paddle(key);
        move_ball();
    }
    return 0;
}