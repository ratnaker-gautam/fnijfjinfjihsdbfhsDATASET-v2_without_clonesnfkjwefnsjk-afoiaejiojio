//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BALL_SIZE 1
#define BRICK_WIDTH 4
#define BRICK_HEIGHT 2
#define NUM_BRICKS 8

typedef struct {
    int x, y;
} Paddle;

typedef struct {
    int x, y;
    int dirX, dirY;
} Ball;

typedef struct {
    int x, y;
    int hit;
} Brick;

Brick bricks[NUM_BRICKS];

void initializeBricks() {
    for (int i = 0; i < NUM_BRICKS; i++) {
        bricks[i].x = (i % 4) * (BRICK_WIDTH + 1);
        bricks[i].y = (i / 4) * (BRICK_HEIGHT + 1);
        bricks[i].hit = 0;
    }
}

void drawPaddle(Paddle paddle) {
    mvprintw(paddle.y, paddle.x, "-------");
}

void drawBall(Ball ball) {
    mvprintw(ball.y, ball.x, "O");
}

void drawBricks() {
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (!bricks[i].hit) {
            mvprintw(bricks[i].y, bricks[i].x, "****");
        }
    }
}

void updateBall(Ball* ball, Paddle paddle) {
    ball->x += ball->dirX;
    ball->y += ball->dirY;

    if (ball->x <= 0 || ball->x >= WIDTH - BALL_SIZE) {
        ball->dirX *= -1; // Bounce off walls
    }
    if (ball->y <= 0) {
        ball->dirY *= -1; // Bounce off the top
    }
    if (ball->y >= HEIGHT) {
        // Ball goes out of bounds, reset position
        ball->x = WIDTH / 2;
        ball->y = HEIGHT / 2;
    }
    if (ball->y == paddle.y - 1 && ball->x >= paddle.x && ball->x < paddle.x + PADDLE_WIDTH) {
        ball->dirY *= -1; // Bounce off paddle
    }
}

void checkCollision(Ball* ball) {
    for (int i = 0; i < NUM_BRICKS; i++) {
        if (!bricks[i].hit) {
            if (ball->x >= bricks[i].x && ball->x < bricks[i].x + BRICK_WIDTH &&
                ball->y >= bricks[i].y && ball->y < bricks[i].y + BRICK_HEIGHT) {
                bricks[i].hit = 1; // Mark brick as hit
                ball->dirY *= -1; // Bounce ball
            }
        }
    }
}

int main() {
    initscr(); // Start ncurses
    noecho(); // Don't echo keyboard input
    curs_set(FALSE);
    keypad(stdscr, TRUE); // Enable keypad input
    timeout(100); // Set input timeout

    Paddle paddle = {WIDTH / 2 - PADDLE_WIDTH / 2, HEIGHT - 1};
    Ball ball = {WIDTH / 2, HEIGHT / 2, 1, 1};
    
    initializeBricks();

    while (1) {
        clear(); // Clear screen
        
        // Draw game objects
        drawBricks();
        drawPaddle(paddle);
        drawBall(ball);

        refresh(); // Refresh screen

        // Read user input 
        int ch = getch();
        if (ch == KEY_LEFT && paddle.x > 0) {
            paddle.x--;
        } else if (ch == KEY_RIGHT && paddle.x < WIDTH - PADDLE_WIDTH) {
            paddle.x++;
        } else if (ch == 'q') {
            break; // Quit the game
        }

        // Update game state
        updateBall(&ball, paddle);
        checkCollision(&ball);
    }

    endwin(); // End ncurses
    return 0;
}