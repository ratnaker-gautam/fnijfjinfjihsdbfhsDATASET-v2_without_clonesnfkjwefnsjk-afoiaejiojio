//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define PADDLE_WIDTH 7
#define BRICK_ROWS 5
#define BRICK_COLS 10
#define BRICK_WIDTH 3
#define BRICK_HEIGHT 1

typedef struct {
    int x, y; // Position
} Ball;

typedef struct {
    int x, y; // Position
} Paddle;

typedef struct {
    bool alive;
} Brick;

Brick bricks[BRICK_ROWS][BRICK_COLS];

void initBricks() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].alive = true;
        }
    }
}

void drawBricks() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].alive) {
                printf("\033[%d;%dH###", 2 + i, 3 * j + 1);
            }
        }
    }
}

void clearScreen() {
    printf("\033[H\033[J");
}

void drawPaddle(Paddle paddle) {
    printf("\033[%d;%dH", HEIGHT - 1, paddle.x);
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        printf("-");
    }
}

void drawBall(Ball ball) {
    printf("\033[%d;%dHO", ball.y, ball.x);
}

void setupGame(Ball *ball, Paddle *paddle) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    paddle->x = WIDTH / 2 - PADDLE_WIDTH / 2;

    initBricks();
}

int getKeyPress() {
    struct termios oldt, newt;
    int c;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    return c;
}

bool isCollision(Ball *ball, Paddle *paddle) {
    return (ball->y == HEIGHT - 2) && (ball->x >= paddle->x) && (ball->x < paddle->x + PADDLE_WIDTH);
}

bool brickCollision(Ball *ball) {
    int brickRow = (ball->y - 2) / BRICK_HEIGHT;
    int brickCol = (ball->x - 1) / BRICK_WIDTH;

    if (brickRow >= 0 && brickRow < BRICK_ROWS && brickCol >= 0 && brickCol < BRICK_COLS) {
        if (bricks[brickRow][brickCol].alive) {
            bricks[brickRow][brickCol].alive = false;
            return true;
        }
    }
    return false;
}

void updateBall(Ball *ball, int *dx, int *dy) {
    ball->x += *dx;
    ball->y += *dy;

    if (ball->x <= 1 || ball->x >= WIDTH) {
        *dx = -(*dx);
    }
    if (ball->y <= 1) {
        *dy = -(*dy);
    }
}

void gameLoop() {
    Ball ball;
    Paddle paddle;
    int dx = 1, dy = -1;
    bool isRunning = true;

    setupGame(&ball, &paddle);

    while (isRunning) {
        clearScreen();
        drawBricks();
        drawPaddle(paddle);
        drawBall(ball);

        updateBall(&ball, &dx, &dy);
        
        // Handle Paddle Movement
        if (getKeyPress() == 'a') {
            if (paddle.x > 1) paddle.x--;
        } else if (getKeyPress() == 'd') {
            if (paddle.x < WIDTH - PADDLE_WIDTH) paddle.x++;
        }

        if (isCollision(&ball, &paddle)) {
            dy = -dy;
        }

        if (brickCollision(&ball)) {
            dy = -dy;
        }

        if (ball.y >= HEIGHT) {
            isRunning = false; // Game Over
        }

        usleep(50000);  // sleep to slow down the game
    }
}

int main() {
    clearScreen();
    printf("Welcome to the Breakout Clone Game!\n");
    printf("Controls: 'a' to move left, 'd' to move right. Press any key to start.\n");
    getchar();  // Wait for user input to start

    gameLoop();

    printf("\033[H\033[JGame Over! Thanks for playing!\n");
    return 0;
}