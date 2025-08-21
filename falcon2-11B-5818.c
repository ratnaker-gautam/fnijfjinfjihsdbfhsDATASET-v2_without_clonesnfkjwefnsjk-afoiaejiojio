//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define PADDING 2
#define BALL_RADIUS 5
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 80
#define PADDLE_SPEED 3

void init_game(int board[HEIGHT][WIDTH], int ball_x, int ball_y, int paddle_x, int paddle_y, int paddle_width, int paddle_height);
void draw_board(int board[HEIGHT][WIDTH], int ball_x, int ball_y, int paddle_x, int paddle_y, int paddle_width, int paddle_height);
void move_ball(int board[HEIGHT][WIDTH], int ball_x, int ball_y, int paddle_x, int paddle_y, int paddle_width, int paddle_height);
void update_paddle(int board[HEIGHT][WIDTH], int paddle_x, int paddle_y, int paddle_width, int paddle_height);
void update_ball(int board[HEIGHT][WIDTH], int ball_x, int ball_y, int paddle_x, int paddle_y, int paddle_width, int paddle_height);

int main() {
    int board[HEIGHT][WIDTH];
    int ball_x, ball_y, paddle_x, paddle_y, paddle_width, paddle_height;
    int paddle_speed;

    init_game(board, ball_x, ball_y, paddle_x, paddle_y, paddle_width, paddle_height);
    while (1) {
        draw_board(board, ball_x, ball_y, paddle_x, paddle_y, paddle_width, paddle_height);
        move_ball(board, ball_x, ball_y, paddle_x, paddle_y, paddle_width, paddle_height);
        update_paddle(board, paddle_x, paddle_y, paddle_width, paddle_height);
        update_ball(board, ball_x, ball_y, paddle_x, paddle_y, paddle_width, paddle_height);
    }

    return 0;
}

void init_game(int board[HEIGHT][WIDTH], int ball_x, int ball_y, int paddle_x, int paddle_y, int paddle_width, int paddle_height) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = 0;
        }
    }

    ball_x = (WIDTH / 2) - BALL_RADIUS;
    ball_y = (HEIGHT / 2) - BALL_RADIUS;
    paddle_x = (WIDTH / 2) - (PADDLE_WIDTH / 2);
    paddle_y = HEIGHT - PADDLE_HEIGHT - PADDLE_SPEED;
    paddle_width = PADDLE_WIDTH;
    paddle_height = PADDLE_HEIGHT;
}

void draw_board(int board[HEIGHT][WIDTH], int ball_x, int ball_y, int paddle_x, int paddle_y, int paddle_width, int paddle_height) {
    printf("   %*s   \n", PADDING, "");
    for (int i = 0; i < HEIGHT; i++) {
        printf("%*s", PADDING, "");
        for (int j = 0; j < WIDTH; j++) {
            if (board[i][j] == 1) {
                printf(" # ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
    printf("   %*s   \n", PADDING, "");
    printf("  Ball  \n");
    printf("   %*s   \n", PADDING, "");
    printf("%*s %*s\n", PADDING, "x", PADDING, "y");
    printf("%*d %*d\n", PADDING, ball_x, PADDING, ball_y);
    printf("  Paddle \n");
    printf("   %*s   \n", PADDING, "");
    printf("%*s %*s\n", PADDING, "x", PADDING, "y");
    printf("%*d %*d\n", PADDING, paddle_x, PADDING, paddle_y);
    printf("  Width  \n");
    printf("   %*s   \n", PADDING, "");
    printf("%*d \n", PADDING, paddle_width);
    printf("  Height \n");
    printf("   %*s   \n", PADDING, "");
    printf("%*d \n", PADDING, paddle_height);
}

void move_ball(int board[HEIGHT][WIDTH], int ball_x, int ball_y, int paddle_x, int paddle_y, int paddle_width, int paddle_height) {
    if (ball_y < PADDING || ball_y > HEIGHT - PADDING) {
        ball_y = (HEIGHT / 2) - BALL_RADIUS;
    }
    if (ball_x < PADDING || ball_x > WIDTH - PADDING) {
        ball_x = (WIDTH / 2) - BALL_RADIUS;
    }
    if (ball_x < paddle_x + paddle_width && ball_y > paddle_y && ball_y < paddle_y + paddle_height) {
        if (ball_x + BALL_RADIUS > paddle_x + paddle_width - BALL_RADIUS) {
            ball_x = (WIDTH / 2) - BALL_RADIUS;
            ball_y = (HEIGHT / 2) - BALL_RADIUS;
        } else {
            ball_x = paddle_x + paddle_width - BALL_RADIUS;
            ball_y = ball_y - BALL_RADIUS;
        }
    }
    board[ball_y][ball_x] = 1;
}

void update_paddle(int board[HEIGHT][WIDTH], int paddle_x, int paddle_y, int paddle_width, int paddle_height) {
    if (paddle_x + paddle_width > WIDTH - PADDING || paddle_x < PADDING) {
        paddle_x = (WIDTH / 2) - (PADDLE_WIDTH / 2);
    }
    if (paddle_y + paddle_height > HEIGHT - PADDING || paddle_y < PADDING) {
        paddle_y = (HEIGHT / 2) - (PADDLE_HEIGHT / 2);
    }
    board[paddle_y][paddle_x] = 2;
}

void update_ball(int board[HEIGHT][WIDTH], int ball_x, int ball_y, int paddle_x, int paddle_y, int paddle_width, int paddle_height) {
    if (ball_x < paddle_x + paddle_width && ball_y > paddle_y && ball_y < paddle_y + paddle_height) {
        if (ball_x + BALL_RADIUS > paddle_x + paddle_width - BALL_RADIUS) {
            ball_x = (WIDTH / 2) - BALL_RADIUS;
            ball_y = (HEIGHT / 2) - BALL_RADIUS;
        } else {
            ball_x = paddle_x + paddle_width - BALL_RADIUS;
            ball_y = ball_y - BALL_RADIUS;
        }
    }
    board[ball_y][ball_x] = 1;
}