//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define BOARD_WIDTH 40
#define BOARD_HEIGHT 20
#define PADDLE_WIDTH 8
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    int x, y;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int alive;
} Brick;

void initBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            bricks[r][c].x = c * 4 + 1;
            bricks[r][c].y = r + 1;
            bricks[r][c].alive = 1;
        }
    }
}

void drawBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            if (bricks[r][c].alive) {
                mvprintw(bricks[r][c].y, bricks[r][c].x, "[]");
            }
        }
    }
}

void drawPaddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, "========");
}

void drawBall(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

void updateBall(Ball *ball, int *dir_x, int *dir_y) {
    ball->x += *dir_x;
    ball->y += *dir_y;

    if (ball->x <= 0 || ball->x >= BOARD_WIDTH - 1) *dir_x = -(*dir_x);
    if (ball->y <= 0) *dir_y = -(*dir_y);
}

int main() {
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(100);

    Paddle paddle = {BOARD_WIDTH / 2 - PADDLE_WIDTH / 2, BOARD_HEIGHT - 1};
    Ball ball = {BOARD_WIDTH / 2, BOARD_HEIGHT / 2};
    int direction_x = 1, direction_y = -1;

    Brick bricks[BRICK_ROWS][BRICK_COLS];
    initBricks(bricks);

    while (1) {
        clear();

        // Draw elements
        drawBricks(bricks);
        drawPaddle(paddle);
        drawBall(ball);

        // Refresh screen
        refresh();

        // Get user input
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x -= 2;
        } else if (ch == KEY_RIGHT && paddle.x < BOARD_WIDTH - PADDLE_WIDTH) {
            paddle.x += 2;
        } else if (ch == 'q') {
            break; // Quit the game
        }

        // Update ball position
        updateBall(&ball, &direction_x, &direction_y);

        // Check for collision with paddle
        if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH) {
            direction_y = -direction_y;
        }

        // Check for collision with bricks
        for (int r = 0; r < BRICK_ROWS; r++) {
            for (int c = 0; c < BRICK_COLS; c++) {
                if (bricks[r][c].alive &&
                    ball.x >= bricks[r][c].x && ball.x <= bricks[r][c].x + 1 &&
                    ball.y == bricks[r][c].y) {
                    bricks[r][c].alive = 0; // Hit the brick
                    direction_y = -direction_y;
                }
            }
        }

        // Check game over
        if (ball.y >= BOARD_HEIGHT) {
            mvprintw(BOARD_HEIGHT / 2, (BOARD_WIDTH - 10) / 2, "GAME OVER!");
            refresh();
            sleep(2);
            break;
        }
    }

    endwin();
    return 0;
}