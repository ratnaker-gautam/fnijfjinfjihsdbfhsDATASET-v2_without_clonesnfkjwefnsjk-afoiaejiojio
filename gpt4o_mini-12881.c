//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: detailed
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>

#define PADDLE_HEIGHT 3
#define PADDLE_WIDTH 1
#define BALL_SIZE 1
#define BOARD_WIDTH 50
#define BOARD_HEIGHT 20

typedef struct {
    int x, y;
    int width, height;
} Paddle;

typedef struct {
    int x, y;
    int directionX, directionY;
} Ball;

void initGame(Paddle *playerPaddle, Paddle *aiPaddle, Ball *ball) {
    playerPaddle->x = 1;
    playerPaddle->y = (BOARD_HEIGHT - PADDLE_HEIGHT) / 2;
    playerPaddle->width = PADDLE_WIDTH;
    playerPaddle->height = PADDLE_HEIGHT;

    aiPaddle->x = BOARD_WIDTH - PADDLE_WIDTH - 1;
    aiPaddle->y = (BOARD_HEIGHT - PADDLE_HEIGHT) / 2;
    aiPaddle->width = PADDLE_WIDTH;
    aiPaddle->height = PADDLE_HEIGHT;

    ball->x = BOARD_WIDTH / 2;
    ball->y = BOARD_HEIGHT / 2;
    ball->directionX = (rand() % 2 == 0) ? 1 : -1; // Randomize initial direction
    ball->directionY = (rand() % 2 == 0) ? 1 : -1; // Randomize initial direction
}

void drawPaddle(Paddle *paddle) {
    for (int i = 0; i < paddle->height; i++) {
        mvprintw(paddle->y + i, paddle->x, "|");
    }
}

void drawBall(Ball *ball) {
    mvprintw(ball->y, ball->x, "O");
}

void moveBall(Ball *ball) {
    ball->x += ball->directionX;
    ball->y += ball->directionY;

    if (ball->y <= 0 || ball->y >= BOARD_HEIGHT - 1) {
        ball->directionY *= -1; // Reverse vertical direction
    }
}

void moveAiPaddle(Ball *ball, Paddle *aiPaddle) {
    if (ball->y < aiPaddle->y) {
        aiPaddle->y = (aiPaddle->y > 0) ? aiPaddle->y - 1 : 0; // Move up
    } else if (ball->y > aiPaddle->y + aiPaddle->height - 1) {
        aiPaddle->y = (aiPaddle->y < BOARD_HEIGHT - PADDLE_HEIGHT) ? aiPaddle->y + 1 : BOARD_HEIGHT - PADDLE_HEIGHT; // Move down
    }
}

void checkCollision(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    // Player Paddle Collision
    if (ball->x == playerPaddle->x + 1 && ball->y >= playerPaddle->y && ball->y < playerPaddle->y + playerPaddle->height) {
        ball->directionX = 1; // Reflect ball's direction
    }
    // AI Paddle Collision
    if (ball->x == aiPaddle->x - 1 && ball->y >= aiPaddle->y && ball->y < aiPaddle->y + aiPaddle->height) {
        ball->directionX = -1; // Reflect ball's direction
    }
}

int main() {
    Paddle playerPaddle, aiPaddle;
    Ball ball;

    srand(time(NULL));
    initscr();            // Initialize the window
    noecho();             // Don't echo pressed keys
    cbreak();             // Disable line buffering
    nodelay(stdscr, TRUE); // Don't block on getch()
    keypad(stdscr, TRUE); // Enable special keys

    initGame(&playerPaddle, &aiPaddle, &ball);

    while (1) {
        clear(); // Clear screen

        drawPaddle(&playerPaddle);
        drawPaddle(&aiPaddle);
        drawBall(&ball);

        // Input Handling
        int ch = getch();
        if (ch == 'q') break; // Quit game
        if (ch == 'w' && playerPaddle.y > 0) playerPaddle.y--; // Move up
        if (ch == 's' && playerPaddle.y < BOARD_HEIGHT - PADDLE_HEIGHT) playerPaddle.y++; // Move down

        moveBall(&ball);
        moveAiPaddle(&ball, &aiPaddle);
        checkCollision(&ball, &playerPaddle, &aiPaddle);

        // Ball reset when it goes out of bounds
        if (ball.x <= 0 || ball.x >= BOARD_WIDTH) {
            initGame(&playerPaddle, &aiPaddle, &ball); // Reset game
        }

        refresh(); // Refresh the screen to show changes
        usleep(50000); // Control the frame rate
    }

    endwin(); // End ncurses mode
    return 0;
}