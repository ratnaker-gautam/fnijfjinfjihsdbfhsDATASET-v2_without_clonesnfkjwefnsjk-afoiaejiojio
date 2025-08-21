//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLUMNS 8

int paddleX;
int ballX, ballY;
int ballDX = 1, ballDY = -1;
int bricks[BRICK_ROWS][BRICK_COLUMNS];

void setup() {
    paddleX = WIDTH / 2 - PADDLE_WIDTH / 2;
    ballX = WIDTH / 2;
    ballY = HEIGHT - 3;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            bricks[i][j] = 1; // All bricks are alive
        }
    }
}

void draw() {
    clear();
    // Draw bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            if (bricks[i][j]) {
                mvaddch(i + 1, j * 5 + 1, '#');
            }
        }
    }

    // Draw paddle
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        mvaddch(HEIGHT - 1, paddleX + i, '=');
    }

    // Draw ball
    mvaddch(ballY, ballX, 'O');

    refresh();
}

void input() {
    int ch = getch();
    if (ch == KEY_LEFT && paddleX > 0) paddleX--;
    if (ch == KEY_RIGHT && paddleX < WIDTH - PADDLE_WIDTH) paddleX++;
}

void update() {
    ballX += ballDX;
    ballY += ballDY;

    // Collision with walls
    if (ballX <= 0 || ballX >= WIDTH - 1) {
        ballDX = -ballDX; // Bounce horizontally
    }
    if (ballY <= 0) {
        ballDY = -ballDY; // Bounce vertically
    }
    if (ballY >= HEIGHT) {
        // Ball fell, game over
        mvprintw(HEIGHT / 2, (WIDTH - 9) / 2, "Game Over!");
        refresh();
        sleep(2);
        endwin();
        exit(0);
    }

    // Collision with paddle
    if (ballY == HEIGHT - 1 && ballX >= paddleX && ballX < paddleX + PADDLE_WIDTH) {
        ballDY = -ballDY; // Bounce off paddle
    }

    // Collision with bricks
    if (ballY < BRICK_ROWS && ballX < WIDTH) {
        if (bricks[ballY][ballX / 5]) {
            bricks[ballY][ballX / 5] = 0; // Destroy brick
            ballDY = -ballDY; // Bounce back
        }
    }
}

int main() {
    initscr();            // Start ncurses mode
    noecho();             // Don't echo pressed keys
    cbreak();             // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys
    timeout(100);         // Set timeout for getch()

    setup();

    while (1) {
        draw();
        input();
        update();
    }

    endwin(); // End ncurses mode
    return 0;
}