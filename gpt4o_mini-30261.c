//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Cryptic
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#define W 80
#define H 24
#define B_WIDTH 6
#define B_HEIGHT 1
#define PADDLE_W 8
#define PADDLE_H 1

typedef struct { 
    int x, y; 
} Vec;

typedef struct { 
    Vec pos; 
    Vec dir; 
} Brick;

typedef struct { 
    Vec pos; 
    Vec dir; 
} Paddle;

Vec ball = {W / 2, H / 2};
Vec ball_dir = {1, -1};
Paddle paddle = {{W / 2 - PADDLE_W / 2, H - 2}, {0, 0}};
Brick bricks[24];

void init_bricks() {
    for (int i = 0; i < 24; i++) {
        bricks[i].pos.x = (i % 10) * 7 + 1;
        bricks[i].pos.y = (i / 10) + 1;
        bricks[i].dir.x = bricks[i].dir.y = 0;
    }
}

int collision_detect() {
    if (ball.y < 1) return 1; // top collision
    if (ball.y >= H - 1) return -1; // bottom
    if (ball.x <= 0 || ball.x >= W - 1) ball_dir.x *= -1; // left/right
    for (int i = 0; i < 24; i++) {
        if (ball.x >= bricks[i].pos.x && ball.x < bricks[i].pos.x + 6 &&
            ball.y == bricks[i].pos.y) {
            ball_dir.y *= -1;
            bricks[i].pos.x = -1; // make it disappear
            return 1; // collided with brick
        }
    }
    if (ball.y == paddle.pos.y - 1 && ball.x >= paddle.pos.x &&
        ball.x < paddle.pos.x + PADDLE_W) {
        ball_dir.y *= -1;
        return 1; // collided with paddle
    }
    return 0; // no collision
}

void draw() {
    clear();
    mvprintw(ball.y, ball.x, "O");
    mvprintw(paddle.pos.y, paddle.pos.x, "========");
    for (int i = 0; i < 24; i++) {
        if (bricks[i].pos.x >= 0)
            mvprintw(bricks[i].pos.y, bricks[i].pos.x, "######");
    }
    refresh();
}

void move_paddle(int dir) {
    paddle.pos.x += dir;
    if (paddle.pos.x < 0) paddle.pos.x = 0;
    if (paddle.pos.x + PADDLE_W >= W) 
        paddle.pos.x = W - PADDLE_W;
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    timeout(100);

    init_bricks();

    while (1) {
        draw();
        int ch = getch();
        if (ch == 'q') break;
        if (ch == KEY_LEFT) move_paddle(-1);
        if (ch == KEY_RIGHT) move_paddle(1);

        ball.x += ball_dir.x;
        ball.y += ball_dir.y;

        if (collision_detect() < 0) {
            mvprintw(H / 2, W / 2 - 5, "Game Over");
            refresh();
            getch();
            break;
        }
    }

    endwin();
    return 0;
}