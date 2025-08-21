//Falcon-180B DATASET v1.0 Category: Breakout Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BLOCK_SIZE 10
#define BLOCK_COLOR 'X'

void drawBoard(int board[10][20]) {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 20; j++) {
            if (board[i][j] == 1) {
                printf("X");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void generateBoard(int board[10][20]) {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 20; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void init() {
    srand(time(NULL));
    int board[10][20];
    generateBoard(board);
    drawBoard(board);
}

void gameLoop() {
    int board[10][20];
    int paddleX = 0;
    int paddleY = 0;
    int ballX = 0;
    int ballY = 0;
    int ballDX = 1;
    int ballDY = 1;
    int score = 0;

    init();

    while (1) {
        system("clear");
        drawBoard(board);
        printf("Score: %d\n", score);

        if (ballX >= 0 && ballX < 20 && ballY >= 0 && ballY < 10) {
            if (board[ballY][ballX] == 1) {
                ballDX = -ballDX;
                ballDY = -ballDY;
            }
        } else {
            score++;
            init();
        }

        if (ballX >= 19 && ballY >= 9) {
            printf("Game Over!\n");
            exit(0);
        }

        if (ballX == paddleX && ballY >= paddleY && ballY <= paddleY + 3) {
            ballDY = -ballDY;
        }

        ballX += ballDX;
        ballY += ballDY;
    }
}

int main() {
    gameLoop();
    return 0;
}