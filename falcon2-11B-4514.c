//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void draw_game_board(int board[][4]) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            printf("%3d", board[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[]) {
    int board[4][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}};
    int ball_x = 2;
    int ball_y = 2;
    int paddle_x = 3;
    int paddle_y = 3;
    int score = 0;
    int level = 1;
    int fps = 60;
    int ball_x_vel = 2;
    int ball_y_vel = 2;
    int paddle_x_vel = 1;
    int paddle_y_vel = 0;
    int i, j;

    srand(time(NULL));

    while (1) {
        draw_game_board(board);
        if (ball_x < 0 || ball_x > 3 || ball_y < 0 || ball_y > 3) {
            ball_x_vel = -ball_x_vel;
            ball_y_vel = -ball_y_vel;
        } else if (board[ball_x][ball_y] == 1) {
            ball_x_vel = -ball_x_vel;
            ball_y_vel = -ball_y_vel;
            score++;
        } else {
            ball_x += ball_x_vel;
            ball_y += ball_y_vel;
        }
        if (ball_x == paddle_x && ball_y == paddle_y) {
            ball_x_vel = -ball_x_vel;
            ball_y_vel = -ball_y_vel;
        } else if (ball_x < paddle_x && ball_y == paddle_y) {
            if (paddle_x_vel < 0) {
                paddle_x_vel = 0;
            } else {
                paddle_x_vel += paddle_y_vel;
            }
        } else if (ball_x > paddle_x && ball_y == paddle_y) {
            if (paddle_x_vel > 0) {
                paddle_x_vel = 0;
            } else {
                paddle_x_vel -= paddle_y_vel;
            }
        } else if (ball_y == paddle_y && ball_x > paddle_x) {
            if (paddle_y_vel > 0) {
                paddle_y_vel = 0;
            } else {
                paddle_y_vel += paddle_x_vel;
            }
        } else if (ball_y == paddle_y && ball_x < paddle_x) {
            if (paddle_y_vel < 0) {
                paddle_y_vel = 0;
            } else {
                paddle_y_vel -= paddle_x_vel;
            }
        }

        if (score >= level * 10) {
            level++;
            ball_x_vel += 0.5;
            ball_y_vel += 0.5;
            ball_x_vel = fmax(1, fmin(2, ball_x_vel));
            ball_y_vel = fmax(1, fmin(2, ball_y_vel));
        }

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                if (board[i][j] == 1) {
                    board[i][j] = 0;
                    score += 10;
                }
            }
        }

        sleep(1 / fps);
    }

    return 0;
}