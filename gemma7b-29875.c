//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 20

#define PADDLE_SIZE 10
#define BALL_SIZE 5

int main() {
    int x_ball = WIDTH / 2;
    int y_ball = HEIGHT - 1;
    int x_paddle_left = 0;
    int y_paddle_left = HEIGHT - PADDLE_SIZE - 1;
    int x_paddle_right = WIDTH - PADDLE_SIZE - 1;
    int y_paddle_right = HEIGHT - PADDLE_SIZE - 1;

    int direction_ball = 1;
    int direction_paddle_left = 0;
    int direction_paddle_right = 0;

    char board[HEIGHT][WIDTH];

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = ' ';
        }
    }

    board[y_ball][x_ball] = 'o';
    board[y_paddle_left][x_paddle_left] = '|';
    board[y_paddle_right][x_paddle_right] = '|';

    while (1) {
        system("clear");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c ", board[i][j]);
            }
            printf("\n");
        }

        if (board[y_ball][x_ball] == 'o' && x_ball == x_paddle_right) {
            direction_ball *= -1;
            direction_paddle_right = 1;
        } else if (board[y_ball][x_ball] == 'o' && x_ball == x_paddle_left) {
            direction_ball *= -1;
            direction_paddle_left = 1;
        } else if (board[y_ball][x_ball] == ' ' && y_ball == 0) {
            direction_ball *= -1;
            direction_paddle_left = 1;
        } else if (board[y_ball][x_ball] == ' ' && y_ball == HEIGHT - 1) {
            direction_ball *= -1;
            direction_paddle_right = 1;
        }

        x_ball += direction_ball;
        y_ball += direction_ball;

        board[y_paddle_left][x_paddle_left] = ' ';
        board[y_paddle_right][x_paddle_right] = ' ';

        board[y_paddle_left][x_paddle_left] = '|';
        board[y_paddle_right][x_paddle_right] = '|';

        sleep(0.1);
    }

    return 0;
}