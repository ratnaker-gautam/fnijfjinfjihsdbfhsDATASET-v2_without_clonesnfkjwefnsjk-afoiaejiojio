//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define BOARD_WIDTH 40
#define BOARD_HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define BRICK_WIDTH 3
#define BRICK_HEIGHT 1

typedef struct {
    int x, y, width, height;
} Paddle;

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
    int isHit;
} Brick;

Paddle paddle;
Ball ball;
Brick bricks[BRICK_ROWS][BRICK_COLS];

void init_game() {
    paddle.x = BOARD_WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = BOARD_HEIGHT - 2;
    paddle.width = PADDLE_WIDTH;
    paddle.height = 1;

    ball.x = BOARD_WIDTH / 2;
    ball.y = BOARD_HEIGHT / 2;
    ball.dx = 1;
    ball.dy = -1;

    for (int i = 0; i < BRICK_ROWS; ++i) {
        for (int j = 0; j < BRICK_COLS; ++j) {
            bricks[i][j].x = j * (BRICK_WIDTH + 1) + 1;
            bricks[i][j].y = i + 1;
            bricks[i][j].isHit = 0;
        }
    }
}

void draw_border() {
    for (int i = 0; i < BOARD_WIDTH + 2; ++i) {
        mvaddch(0, i, '#');
        mvaddch(BOARD_HEIGHT + 1, i, '#');
    }
    for (int i = 0; i < BOARD_HEIGHT + 2; ++i) {
        mvaddch(i, 0, '#');
        mvaddch(i, BOARD_WIDTH + 1, '#');
    }
}

void draw_paddle() {
    for (int i = 0; i < paddle.width; ++i) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }
}

void draw_ball() {
    mvaddch(ball.y, ball.x, 'O');
}

void draw_bricks() {
    for (int i = 0; i < BRICK_ROWS; ++i) {
        for (int j = 0; j < BRICK_COLS; ++j) {
            if (!bricks[i][j].isHit) {
                for (int k = 0; k < BRICK_WIDTH; ++k) {
                    mvaddch(bricks[i][j].y, bricks[i][j].x + k, '#');
                }
            }
        }
    }
}

void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 1 || ball.x >= BOARD_WIDTH) {
        ball.dx = -ball.dx;
    }
    if (ball.y <= 1) {
        ball.dy = -ball.dy;
    }
    if (ball.y >= BOARD_HEIGHT) {
        ball.dy = -ball.dy; // Ball will bounce back for simplicity
        ball.y = BOARD_HEIGHT / 2; // Reset the position
    }
    
    // Paddle collision
    if (ball.y == paddle.y && ball.x >= paddle.x && ball.x < paddle.x + paddle.width) {
        ball.dy = -ball.dy;
    }

    // Brick collision
    for (int i = 0; i < BRICK_ROWS; ++i) {
        for (int j = 0; j < BRICK_COLS; ++j) {
            if (!bricks[i][j].isHit &&
                ball.x >= bricks[i][j].x && ball.x < bricks[i][j].x + BRICK_WIDTH &&
                ball.y == bricks[i][j].y) {
                bricks[i][j].isHit = 1;
                ball.dy = -ball.dy;
            }
        }
    }
}

void move_paddle(int direction) {
    paddle.x += direction;
    if (paddle.x < 1) {
        paddle.x = 1;
    }
    if (paddle.x + paddle.width > BOARD_WIDTH) {
        paddle.x = BOARD_WIDTH - paddle.width;
    }
}

int main() {
    initscr(); // Initialize ncurses
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(100);

    init_game();

    while (1) {
        clear();
        draw_border();
        draw_bricks();
        draw_paddle();
        draw_ball();
        refresh();
        
        int ch = getch();
        if (ch == KEY_LEFT) {
            move_paddle(-1);
        } else if (ch == KEY_RIGHT) {
            move_paddle(1);
        } else if (ch == 'q') {
            break; // Quit game
        }

        update_ball();
        usleep(50000); // Control the game speed
    }
    
    endwin();
    return 0;
}