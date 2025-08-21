//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 3
#define BRICK_WIDTH 5
#define BRICK_HEIGHT 2
#define TOTAL_BRICKS 40

typedef struct {
    int x;
    int y;
} Paddle;

typedef struct {
    int x;
    int y;
    int exist; // 1 if exists, 0 if hidden
} Brick;

typedef struct {
    int x;
    int y;
    int directionX;
    int directionY;
} Ball;

Paddle paddle;
Ball ball;
Brick bricks[TOTAL_BRICKS];

void init() {
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100);
    srand(time(NULL));

    // Initialize paddle
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 1;

    // Initialize ball
    ball.x = paddle.x + PADDLE_WIDTH / 2;
    ball.y = paddle.y - 1;
    ball.directionX = 1;
    ball.directionY = -1;

    // Initialize bricks
    for (int i = 0; i < TOTAL_BRICKS; i++) {
        bricks[i].x = (i % (WIDTH / BRICK_WIDTH)) * BRICK_WIDTH;
        bricks[i].y = (i / (WIDTH / BRICK_WIDTH)) * BRICK_HEIGHT + 1;
        bricks[i].exist = 1;
    }
}

void draw() {
    clear();

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }

    // Draw ball
    mvaddch(ball.y, ball.x, 'o');

    // Draw bricks
    for (int i = 0; i < TOTAL_BRICKS; i++) {
        if (bricks[i].exist) {
            for (int j = 0; j < BRICK_HEIGHT; j++) {
                mvaddch(bricks[i].y + j, bricks[i].x, '#');
            }
        }
    }

    refresh();
}

void movePaddle(int direction) {
    if (direction == KEY_LEFT && paddle.x > 0) {
        paddle.x--;
    } else if (direction == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
        paddle.x++;
    }
}

void moveBall() {
    ball.x += ball.directionX;
    ball.y += ball.directionY;

    // Collision with walls
    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.directionX *= -1;
    }
    if (ball.y <= 0) {
        ball.directionY *= -1;
    }

    // Collision with paddle
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.directionY *= -1;
    }

    // Collision with bricks
    for (int i = 0; i < TOTAL_BRICKS; i++) {
        if (bricks[i].exist &&
            ball.x >= bricks[i].x && ball.x < bricks[i].x + BRICK_WIDTH &&
            ball.y >= bricks[i].y && ball.y < bricks[i].y + BRICK_HEIGHT) {
            
            bricks[i].exist = 0;
            ball.directionY *= -1;
            break;
        }
    }

    // Check for game over
    if (ball.y >= HEIGHT) {
        mvprintw(HEIGHT / 2, WIDTH / 2 - 10, "Game Over!");
        refresh();
        getch();
        exit(0);
    }
}

int main() {
    init();

    while (1) {
        draw();
        int ch = getch();
        if (ch == KEY_LEFT || ch == KEY_RIGHT) {
            movePaddle(ch);
        }
        moveBall();
        napms(50);
    }

    endwin();
    return 0;
}