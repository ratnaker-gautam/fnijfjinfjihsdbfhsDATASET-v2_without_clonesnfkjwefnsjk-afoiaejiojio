//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

void initBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = '-';
        }
    }
}

void printBoard(char board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int getRandomNumber(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int getRandomPosition(char board[ROWS][COLS]) {
    int i, j;
    while (1) {
        i = getRandomNumber(0, ROWS - 1);
        j = getRandomNumber(0, COLS - 1);
        if (board[i][j] == '-') {
            return i * COLS + j;
        }
    }
}

int main() {
    srand(time(NULL));

    char board[ROWS][COLS];
    initBoard(board);

    int playerScore = 0, computerScore = 0;

    while (1) {
        printBoard(board);

        int position;
        if (playerScore % 2 == 0) {
            position = getRandomPosition(board);
            board[position / COLS][position % COLS] = 'X';
            playerScore++;
        } else {
            position = getRandomPosition(board);
            board[position / COLS][position % COLS] = 'O';
            computerScore++;
        }

        int gameOver = 0;
        if (playerScore == 3 || computerScore == 3) {
            printf("Game over! Player score: %d, Computer score: %d\n", playerScore, computerScore);
            gameOver = 1;
        } else if (playerScore + computerScore == 6) {
            printf("Tie game! Player score: %d, Computer score: %d\n", playerScore, computerScore);
            gameOver = 1;
        }

        if (gameOver) {
            break;
        }
    }

    return 0;
}