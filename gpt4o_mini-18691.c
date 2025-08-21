//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: genius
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
    int width;
    int height;
} Paddle;

typedef struct {
    int x, y;
    int width, height;
    int hit;
} Brick;

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

Paddle paddle;
Ball ball;
Brick bricks[BRICK_ROWS][BRICK_COLS];

void init_game() {
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 2;
    paddle.width = PADDLE_WIDTH;
    paddle.height = 1;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 3;
    ball.dx = 1;
    ball.dy = -1;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].x = j * 4 + 1;
            bricks[i][j].y = i + 1;
            bricks[i][j].width = 3;
            bricks[i][j].height = 1;
            bricks[i][j].hit = 0;
        }
    }
}

void draw_paddle() {
    for (int i = 0; i < paddle.width; i++) {
        mvaddch(paddle.y, paddle.x + i, '#');
    }
}

void draw_ball() {
    mvaddch(ball.y, ball.x, 'O');
}

void draw_bricks() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].hit) {
                for (int k = 0; k < bricks[i][j].width; k++) {
                    mvaddch(bricks[i][j].y, bricks[i][j].x + k, '*');
                }
            }
        }
    }
}

void check_collision() {
    // Ball and paddle collision
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + paddle.width) {
        ball.dy = -ball.dy;
    }

    // Ball and brick collision
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].hit && ball.x >= bricks[i][j].x && ball.x < bricks[i][j].x + bricks[i][j].width &&
                ball.y == bricks[i][j].y) {
                ball.dy = -ball.dy;
                bricks[i][j].hit = 1;
            }
        }
    }
}

void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dx = -ball.dx;
    }
    if (ball.y <= 0) {
        ball.dy = -ball.dy;
    }
    if (ball.y >= HEIGHT) {
        ball.x = WIDTH / 2;
        ball.y = HEIGHT - 3;
        ball.dx = 1;
        ball.dy = -1;
    }
}

void move_paddle(int dir) {
    paddle.x += dir;
    if (paddle.x < 0) paddle.x = 0;
    if (paddle.x > WIDTH - paddle.width) paddle.x = WIDTH - paddle.width;
}

int main() {
    srand(time(NULL));
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    nodelay(stdscr, TRUE);

    init_game();

    while (1) {
        clear();
        draw_bricks();
        draw_paddle();
        draw_ball();
        check_collision();
        update_ball();

        int ch = getch();
        if (ch == KEY_LEFT) {
            move_paddle(-1);
        } else if (ch == KEY_RIGHT) {
            move_paddle(1);
        } else if (ch == 'q') {
            break; // Exit the game
        }

        refresh();
        napms(50);
    }

    endwin();
    return 0;
}