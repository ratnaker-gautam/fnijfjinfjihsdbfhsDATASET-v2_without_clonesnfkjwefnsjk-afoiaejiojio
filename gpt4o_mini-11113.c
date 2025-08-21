//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 24
#define PADDLE_WIDTH 15
#define BRICK_ROWS 5
#define BRICK_COLS 12

typedef struct {
    int x, y;
    int width, height;
} Paddle;

typedef struct {
    int x, y;
    int isActive;
} Ball;

typedef struct {
    int x, y;
    int isActive;
} Brick;

void initBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            bricks[row][col].x = col * 6 + 2;
            bricks[row][col].y = row + 1;
            bricks[row][col].isActive = 1; // Active brick
        }
    }
}

void drawBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            if (bricks[row][col].isActive) {
                mvprintw(bricks[row][col].y, bricks[row][col].x, "#####");
            }
        }
    }
}

void drawPaddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, "%s", "---------------");
}

void drawBall(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

void initGame(Paddle *paddle, Ball *ball, Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle->y = HEIGHT - 2;
    paddle->width = PADDLE_WIDTH;
    paddle->height = 1;

    ball->x = paddle->x + (paddle->width / 2);
    ball->y = paddle->y - 1;
    ball->isActive = 1;

    initBricks(bricks);
}

void updateBall(Ball *ball, Paddle paddle, Brick bricks[BRICK_ROWS][BRICK_COLS], int *dx, int *dy) {
    if (ball->isActive) {
        ball->x += *dx;
        ball->y += *dy;

        // Detect collision with walls
        if (ball->x <= 0 || ball->x >= WIDTH - 1) {
            *dx = -(*dx);
        }

        if (ball->y <= 0) {
            *dy = -(*dy);
        }

        // Detect collision with paddle
        if (ball->y == paddle.y - 1 && ball->x >= paddle.x && ball->x <= paddle.x + paddle.width) {
            *dy = -(*dy);
        }

        // Detect collision with bricks
        for (int row = 0; row < BRICK_ROWS; row++) {
            for (int col = 0; col < BRICK_COLS; col++) {
                if (bricks[row][col].isActive) {
                    if (ball->x >= bricks[row][col].x && ball->x < bricks[row][col].x + 5 && 
                        ball->y == bricks[row][col].y) {
                        bricks[row][col].isActive = 0; // Deactivate brick
                        *dy = -(*dy);
                    }
                }
            }
        }

        // Check if ball falls below the paddle (game over)
        if (ball->y >= HEIGHT) {
            ball->isActive = 0; // End game
        }
    }
}

int main() {
    Paddle paddle;
    Ball ball;
    Brick bricks[BRICK_ROWS][BRICK_COLS];
    int dx = 1, dy = -1; // Variable to change direction of ball

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    initGame(&paddle, &ball, bricks);

    while (1) {
        clear();
        drawBricks(bricks);
        drawPaddle(paddle);
        drawBall(ball);
        refresh();

        if (ball.isActive) {
            updateBall(&ball, paddle, bricks, &dx, &dy);
        }

        int ch = getch();
        switch (ch) {
            case KEY_LEFT:
                if (paddle.x > 0) {
                    paddle.x -= 2;
                }
                break;
            case KEY_RIGHT:
                if (paddle.x < WIDTH - PADDLE_WIDTH) {
                    paddle.x += 2;
                }
                break;
            case 'q':
                endwin();
                return 0;
        }

        usleep(50000); // Delay to control game speed
    }

    endwin();
    return 0;
}