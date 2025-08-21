//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 30
#define HEIGHT 10
#define PADDLE_WIDTH 7
#define BRICK_ROWS 3
#define BRICK_COLS 10
#define BRICK_WIDTH 3
#define BRICK_HEIGHT 1

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int alive;
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[BRICK_ROWS * BRICK_COLS];

void init_game() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = 1;

    paddle.x = (WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = HEIGHT - 1;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i * BRICK_COLS + j].x = j * (BRICK_WIDTH + 1) + 1;
            bricks[i * BRICK_COLS + j].y = i + 1;
            bricks[i * BRICK_COLS + j].alive = 1;
        }
    }
}

void draw_ball() {
    mvprintw(ball.y, ball.x, "O");
}

void draw_paddle() {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvprintw(paddle.y, paddle.x + i, "=");
    }
}

void draw_bricks() {
    for (int i = 0; i < BRICK_ROWS * BRICK_COLS; i++) {
        if (bricks[i].alive) {
            mvprintw(bricks[i].y, bricks[i].x, "#");
        }
    }
}

void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Wall collision
    if (ball.x <= 0 || ball.x >= WIDTH - 1) ball.dx *= -1;
    if (ball.y <= 0) ball.dy *= -1;

    // Paddle collision
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.dy *= -1;
    }

    // Bottom collision
    if (ball.y >= HEIGHT) {
        ball.x = WIDTH / 2;
        ball.y = HEIGHT / 2;
        ball.dx = 1;
        ball.dy = 1; // Reset ball
    }
}

void check_brick_collision() {
    for (int i = 0; i < BRICK_ROWS * BRICK_COLS; i++) {
        if (bricks[i].alive) {
            if (ball.x >= bricks[i].x && ball.x < bricks[i].x + BRICK_WIDTH && 
                ball.y == bricks[i].y) {
                bricks[i].alive = 0;
                ball.dy *= -1;
            }
        }
    }
}

void move_paddle(int direction) {
    paddle.x += direction;
    if (paddle.x < 0) {
        paddle.x = 0;
    }
    if (paddle.x > WIDTH - PADDLE_WIDTH) {
        paddle.x = WIDTH - PADDLE_WIDTH;
    }
}

int main() {
    initscr();              // Start curses mode
    cbreak();               // Disable line buffering
    noecho();               // Don't echo input
    nodelay(stdscr, TRUE); // Non-blocking input
    keypad(stdscr, TRUE);  // Enable special keys handling

    init_game();

    while (1) {
        clear();
        draw_ball();
        draw_paddle();
        draw_bricks();
        refresh();
        
        update_ball();
        check_brick_collision();

        int ch = getch();
        if (ch == KEY_LEFT) {
            move_paddle(-1);
        }
        else if (ch == KEY_RIGHT) {
            move_paddle(1);
        }
        usleep(50000); // Sleep for 50 milliseconds
    }

    endwin(); // Close the curses mode
    return 0;
}