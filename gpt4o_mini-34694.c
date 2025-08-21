//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 15
#define PADDLE_WIDTH 7
#define EMPTY ' '
#define BRICK '#'
#define PADDLE '='
#define BALL 'O'
#define BRICK_COUNT 20

typedef struct {
    int x;
    int y;
} Ball;

typedef struct {
    int x;
    int y;
    int width;
} Paddle;

typedef struct {
    int x;
    int y;
} Brick;

Brick bricks[BRICK_COUNT];
int score = 0;
int lives = 3;

void initializeBricks() {
    for (int i = 0; i < BRICK_COUNT; i++) {
        bricks[i].x = (i % (WIDTH / 2)) * 2 + 1;
        bricks[i].y = i / (WIDTH / 2);
    }
}

void draw(Paddle paddle, Ball ball) {
    clear();
    
    // Draw bricks
    for (int i = 0; i < BRICK_COUNT; i++) {
        if (bricks[i].y >= 0) {
            mvaddch(bricks[i].y, bricks[i].x, BRICK);
        }
    }
    
    // Draw paddle
    for (int i = 0; i < paddle.width; i++) {
        mvaddch(paddle.y, paddle.x + i, PADDLE);
    }
    
    // Draw ball
    mvaddch(ball.y, ball.x, BALL);
    
    // Draw score and lives
    mvprintw(0, 0, "Score: %d  Lives: %d", score, lives);
    
    refresh();
}

int collision(Ball ball, Paddle paddle) {
    return (ball.y == paddle.y && ball.x >= paddle.x && ball.x < (paddle.x + paddle.width));
}

int brickCollision(Ball *ball) {
    for (int i = 0; i < BRICK_COUNT; i++) {
        if (bricks[i].y >= 0 && ball->y == bricks[i].y && ball->x == bricks[i].x) {
            bricks[i].y = -1;  // Remove the brick
            return 1; // Collision occurred
        }
    }
    return 0; // No collision
}

void updateBallPosition(Ball *ball, int *dx, int *dy) {
    ball->x += *dx;
    ball->y += *dy;

    // Check boundaries
    if (ball->x >= WIDTH - 1 || ball->x <= 0) {
        *dx = -(*dx);
    }
    if (ball->y <= 0) {
        *dy = -(*dy);
    }
}

int main() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100); // Non-blocking input

    Paddle paddle = { WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1, PADDLE_WIDTH };
    Ball ball = { WIDTH / 2, HEIGHT / 2 };
    int dx = 1, dy = 1;

    initializeBricks();

    while (lives > 0) {
        draw(paddle, ball);
        
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        }
        if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x++;
        }

        updateBallPosition(&ball, &dx, &dy);

        if (collision(ball, paddle)) {
            dy = -dy; // Bounce off the paddle
        }

        if (ball.y >= HEIGHT) {
            lives--;
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2;
            dx = 1;
            dy = 1;
        }
        
        if (brickCollision(&ball)) {
            dy = -dy; // Change direction if a brick is hit
            score += 10;
        }
        
        usleep(100000); // Sleep for 0.1 seconds
    }

    mvprintw(HEIGHT / 2, WIDTH / 3, "Game Over! Your Score: %d", score);
    refresh();
    getch();

    endwin();
    return 0;
}