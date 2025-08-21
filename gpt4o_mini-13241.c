//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: distributed
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_BRICKS 30
#define PADDLE_WIDTH 7
#define BALL_CHAR 'O'
#define BRICK_CHAR '#'

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y, dx, dy;
} Ball;

typedef struct {
    int x, y;
    int active;
} Brick;

Paddle paddle;
Ball ball;
Brick bricks[NUM_BRICKS];

void initialize_game() {
    paddle.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = HEIGHT - 2;

    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = 1;
    ball.dy = -1;

    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = (i % (WIDTH / 4)) * 4 + 2; // spread bricks across the width
        bricks[i].y = i / (WIDTH / 4) + 2; // stack bricks vertically
        bricks[i].active = 1; // active bricks
    }
}

void draw_paddle() {
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }
}

void draw_ball() {
    mvaddch(ball.y, ball.x, BALL_CHAR);
}

void draw_bricks() {
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].active) {
            mvaddch(bricks[i].y, bricks[i].x, BRICK_CHAR);
        }
    }
}

void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 0 || ball.x >= WIDTH - 1) {
        ball.dx = -ball.dx; // bounce off walls
    }
    if (ball.y <= 0) {
        ball.dy = -ball.dy; // bounce off ceiling
    }
    if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_WIDTH) {
        ball.dy = -ball.dy; // bounce off paddle
    }
    if (ball.y >= HEIGHT - 1) {
        ball.x = WIDTH / 2; // reset ball position
        ball.y = HEIGHT / 2;
        ball.dx = 1;
        ball.dy = -1; // reset direction
    }
    
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (bricks[i].active && ball.x == bricks[i].x && ball.y == bricks[i].y) {
            bricks[i].active = 0; // break the brick
            ball.dy = -ball.dy; // bounce back
            break;
        }
    }
}

void handle_input(int ch) {
    switch (ch) {
        case KEY_LEFT:
            if (paddle.x > 0) paddle.x--;
            break;
        case KEY_RIGHT:
            if (paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;
            break;
        default:
            break;
    }
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(100);
    initialize_game();

    while (1) {
        clear();
        draw_bricks();
        draw_paddle();
        draw_ball();
        refresh();

        int ch = getch();
        handle_input(ch);
        update_ball();
        
        if (ch == 'q') break; // quit game
    }

    endwin();
    return 0;
}