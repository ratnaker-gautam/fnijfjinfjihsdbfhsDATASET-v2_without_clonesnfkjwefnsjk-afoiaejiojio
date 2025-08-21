//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define PADDLE_LENGTH 10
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
    int active;
} Brick;

void draw_paddle(Paddle paddle) {
    for (int i = 0; i < PADDLE_LENGTH; i++) {
        mvaddch(paddle.y, paddle.x + i, '=');
    }
}

void draw_ball(Ball ball) {
    mvaddch(ball.y, ball.x, 'O');
}

void draw_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].active) {
                mvaddch(bricks[i][j].y, bricks[i][j].x, '#');
            }
        }
    }
}

void initialize_bricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].x = j * (WIDTH / BRICK_COLS) + 1;
            bricks[i][j].y = i + 1;
            bricks[i][j].active = 1;
        }
    }
}

int main() {
    initscr();
    noecho();
    curs_set(FALSE);
    srand(time(NULL));
    
    int ch;
    Paddle paddle = {WIDTH / 2 - PADDLE_LENGTH / 2, HEIGHT - 1};
    Ball ball = {WIDTH / 2, HEIGHT - 2};
    int ball_dx = 1, ball_dy = -1; // ball direction
    Brick bricks[BRICK_ROWS][BRICK_COLS];
    initialize_bricks(bricks);
    
    while (1) {
        clear();
        
        draw_bricks(bricks);
        draw_paddle(paddle);
        draw_ball(ball);
        
        if (ball.x <= 0 || ball.x >= WIDTH - 1) ball_dx *= -1;
        if (ball.y <= 0) ball_dy *= -1;

        if (ball.y == paddle.y - 1 && ball.x >= paddle.x && ball.x < paddle.x + PADDLE_LENGTH) {
            ball_dy *= -1;
        } else if (ball.y >= HEIGHT) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "GAME OVER");
            refresh();
            break;
        }
        
        for (int i = 0; i < BRICK_ROWS; i++) {
            for (int j = 0; j < BRICK_COLS; j++) {
                if (bricks[i][j].active && ball.y == bricks[i][j].y && ball.x >= bricks[i][j].x && ball.x < bricks[i][j].x + (WIDTH / BRICK_COLS) - 1) {
                    bricks[i][j].active = 0;
                    ball_dy *= -1;
                }
            }
        }
        
        ball.x += ball_dx;
        ball.y += ball_dy;

        refresh();
        usleep(50000); // Control game speed
        
        ch = getch();
        if (ch == 'q') break; // Exit on 'q'
        if (ch == KEY_LEFT && paddle.x > 0) paddle.x--;
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_LENGTH) paddle.x++;
    }
    
    endwin();
    return 0;
}