//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 20
#define BLOCK_SIZE 5
#define PADDLE_SIZE 2
#define PADDLE_SPEED 10
#define BALL_SPEED 10
#define BALL_SIZE 3
#define NUM_LIVES 3

char board[NUM_ROWS][NUM_COLS];
int paddleX, paddleY;
int ballX, ballY;
int ballDX, ballDY;
int score;
int lives;

void initBoard() {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            board[i][j] = '-';
        }
    }
    paddleX = (NUM_COLS - 1) / 2;
    paddleY = NUM_ROWS - 1;
    ballX = PADDLE_SIZE + 1;
    ballY = NUM_ROWS - 1;
    ballDX = BALL_SPEED;
    ballDY = BALL_SPEED;
    score = 0;
    lives = NUM_LIVES;
}

void drawBoard() {
    for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

void movePaddle(int dx) {
    if (paddleX + dx >= 0 && paddleX + dx < NUM_COLS) {
        paddleX += dx;
    }
}

void moveBall() {
    ballX += ballDX;
    ballY += ballDY;

    if (ballX < 0) {
        ballDX = BALL_SPEED;
    } else if (ballX + BALL_SIZE >= NUM_COLS) {
        ballDX = -BALL_SPEED;
    }

    if (ballY < 0) {
        ballY = 0;
        ballDY = BALL_SPEED;
    } else if (ballY + BALL_SIZE >= NUM_ROWS) {
        lives--;
        initBoard();
    }
}

void checkCollision() {
    if (ballX <= PADDLE_SIZE + paddleX &&
        ballX + BALL_SIZE >= paddleX &&
        ballY >= paddleY - PADDLE_SIZE &&
        ballY <= paddleY + PADDLE_SIZE) {
        ballDX = -ballDX;
    }
}

void gameLoop() {
    srand(time(NULL));

    initBoard();

    while (lives > 0) {
        drawBoard();
        moveBall();
        checkCollision();
        usleep(100000);
    }

    printf("Game Over! Your score is %d\n", score);
}

int main() {
    gameLoop();

    return 0;
}