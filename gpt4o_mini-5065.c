//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Ken Thompson
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
} Paddle;

void init_bricks(int bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            bricks[row][col] = 1; // 1 means brick present
        }
    }
}

void draw_bricks(int bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICK_COLS; col++) {
            if (bricks[row][col]) {
                mvprintw(row + 2, col * 4 + 2, "####");
            }
        }
    }
}

void draw_paddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, "~~~~~~~");
}

void draw_ball(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

void update_ball(Ball *ball, Paddle paddle, int bricks[BRICK_ROWS][BRICK_COLS]) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Collision with walls
    if (ball->x <= 1 || ball->x >= WIDTH - 2) {
        ball->dx = -ball->dx; // reverse direction
    }
    if (ball->y <= 0) {
        ball->dy = -ball->dy; // reverse direction
    }

    // Collision with paddle
    if (ball->y == paddle.y - 1 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        ball->dy = -ball->dy; // bounce off paddle
    }

    // Collision with bricks
    if (ball->y < HEIGHT / 2) {
        for (int row = 0; row < BRICK_ROWS; row++) {
            for (int col = 0; col < BRICK_COLS; col++) {
                if (bricks[row][col]) {
                    if (ball->y == row + 2 && ball->x >= col * 4 + 2 && ball->x < col * 4 + 6) {
                        bricks[row][col] = 0; // remove brick
                        ball->dy = -ball->dy; // bounce off
                    }
                }
            }
        }
    }

    // Check if ball fell below the paddle
    if (ball->y >= HEIGHT) {
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
}

int main() {
    initscr(); // Start curses mode
    noecho();
    curs_set(0);
    srand(time(NULL));

    int bricks[BRICK_ROWS][BRICK_COLS];
    init_bricks(bricks);

    Paddle paddle = { WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1 };
    Ball ball = { WIDTH / 2, HEIGHT / 2, 1, -1 };

    while (1) {
        clear();
        draw_bricks(bricks);
        draw_paddle(paddle);
        draw_ball(ball);
        refresh();

        int ch = getch();
        if (ch == 'q') break; // Quit game
        if (ch == KEY_LEFT && paddle.x > 1) paddle.x -= 2;
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH - 1) paddle.x += 2;

        update_ball(&ball, paddle, bricks);
        napms(100); // Control the speed of the game
    }

    endwin(); // End curses mode
    return 0;
}