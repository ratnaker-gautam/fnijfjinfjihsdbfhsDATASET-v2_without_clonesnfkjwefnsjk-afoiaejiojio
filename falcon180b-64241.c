//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 60

void init_board(char board[][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = '#';
        }
    }
}

void draw_board(char board[][HEIGHT]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    char board[HEIGHT][WIDTH];
    init_board(board);

    int ball_x = rand() % WIDTH;
    int ball_y = rand() % HEIGHT;
    int ball_dx = 1;
    int ball_dy = 1;

    while (1) {
        draw_board(board);

        if (ball_x >= WIDTH - 1) {
            ball_dx = -1;
            ball_x = WIDTH - 2;
        } else if (ball_x <= 0) {
            ball_dx = 1;
            ball_x = 1;
        }

        if (ball_y >= HEIGHT - 1) {
            ball_dy = -1;
            ball_y = HEIGHT - 2;
        } else if (ball_y <= 0) {
            ball_dy = 1;
            ball_y = 1;
        }

        board[ball_y][ball_x] = 'O';

        usleep(100000);
    }

    return 0;
}