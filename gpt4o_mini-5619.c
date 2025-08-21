//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_HEIGHT 4
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'

typedef struct {
    int y, x;
} Ball;

typedef struct {
    int y, x;
} Paddle;

void initialize();
void cleanup();
void drawBorders();
void drawPaddle(Paddle *paddle);
void drawBall(Ball *ball);
void updateBall(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle);
void aiMovement(Ball *ball, Paddle *aiPaddle);

int main() {
    initialize();

    Paddle playerPaddle = {HEIGHT / 2 - PADDLE_HEIGHT / 2, 1};
    Paddle aiPaddle = {HEIGHT / 2 - PADDLE_HEIGHT / 2, WIDTH - 2};
    Ball ball = {HEIGHT / 2, WIDTH / 2};

    int ballDirectionY = 1;
    int ballDirectionX = 1;

    while (1) {
        clear();
        drawBorders();
        drawPaddle(&playerPaddle);
        drawPaddle(&aiPaddle);
        drawBall(&ball);

        // Update Ball
        if (ball.y <= 1 || ball.y >= HEIGHT - 1) {
            ballDirectionY *= -1; // Bounce back on hitting top or bottom
        }
        ball.y += ballDirectionY;
        ball.x += ballDirectionX;

        // Check player paddle collision
        if (ball.x == playerPaddle.x + 1 && ball.y >= playerPaddle.y && ball.y < playerPaddle.y + PADDLE_HEIGHT) {
            ballDirectionX *= -1;
        }

        // AI movement
        aiMovement(&ball, &aiPaddle);

        // Check AI paddle collision
        if (ball.x == aiPaddle.x - 1 && ball.y >= aiPaddle.y && ball.y < aiPaddle.y + PADDLE_HEIGHT) {
            ballDirectionX *= -1;
        }

        // Check for ball out of bounds
        if (ball.x <= 0 || ball.x >= WIDTH) {
            ball = (Ball){HEIGHT / 2, WIDTH / 2}; // Reset ball position
            ballDirectionX *= -1; // Change direction
            ballDirectionY = (rand() % 2 == 0) ? 1 : -1; // Random vertical direction
        }

        refresh();
        usleep(100000); // Delay to manage the frame rate

        // Move player paddle
        int ch = getch();
        if (ch == 'w' && playerPaddle.y > 1) {
            playerPaddle.y--;
        } else if (ch == 's' && playerPaddle.y < HEIGHT - PADDLE_HEIGHT - 1) {
            playerPaddle.y++;
        }
    }

    cleanup();
    return 0;
}

void initialize() {
    initscr(); // Start ncurses
    noecho(); // Don't echo pressed keys
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable keyboard mapping
    curs_set(0); // Hide cursor
    timeout(100); // Set getch() timeout
}

void cleanup() {
    endwin(); // End ncurses mode
}

void drawBorders() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '-');
        mvaddch(HEIGHT, i, '-');
    }
    for (int i = 0; i <= HEIGHT; i++) {
        mvaddch(i, 0, '|');
        mvaddch(i, WIDTH - 1, '|');
    }
}

void drawPaddle(Paddle *paddle) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
        mvaddch(paddle->y + i, paddle->x, PADDLE_SYMBOL);
    }
}

void drawBall(Ball *ball) {
    mvaddch(ball->y, ball->x, BALL_SYMBOL);
}

void aiMovement(Ball *ball, Paddle *aiPaddle) {
    if (ball->y < aiPaddle->y) {
        if (aiPaddle->y > 1) aiPaddle->y--;
    } else if (ball->y > aiPaddle->y + PADDLE_HEIGHT - 1) {
        if (aiPaddle->y < HEIGHT - PADDLE_HEIGHT - 1) aiPaddle->y++;
    }
}