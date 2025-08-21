//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define BLOCK_SIZE 10
#define NUM_ROWS 3
#define NUM_COLS (WIDTH / BLOCK_SIZE)

void draw_board(int board[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            if (board[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generate_board(int board[NUM_ROWS][NUM_COLS]) {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = (rand() % 2)? 1 : 0;
        }
    }
}

int main() {
    srand(time(NULL));

    int board[NUM_ROWS][NUM_COLS];
    generate_board(board);

    int ball_x = (WIDTH - BLOCK_SIZE) / 2;
    int ball_y = HEIGHT - 1;
    int ball_dx = 3;
    int ball_dy = -3;

    int paddle_x = (WIDTH - BLOCK_SIZE) / 2 - 1;

    while (1) {
        system("clear");
        draw_board(board);

        if (ball_x + BLOCK_SIZE > WIDTH || ball_x < 0) {
            ball_dx = -ball_dx;
        }

        if (ball_y + BLOCK_SIZE > HEIGHT || ball_y < 0) {
            ball_dy = -ball_dy;
        }

        ball_x += ball_dx;
        ball_y += ball_dy;

        if (ball_x + BLOCK_SIZE > paddle_x && ball_x < paddle_x + BLOCK_SIZE) {
            ball_dy = -ball_dy;
        }

        if (ball_y + BLOCK_SIZE > HEIGHT - 1) {
            printf("Game over!\n");
            break;
        }

        usleep(10000);
    }

    return 0;
}