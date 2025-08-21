//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE];
char player = 'X', computer = 'O';

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }
}

void printBoard() {
    printf("  0   1   2 \n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d", i);
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf(" ---|---|--- \n");
        }
    }
}

bool isBoardFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

bool checkWin(char mark) {
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)) {
            return true;
        }
    }
    return (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
           (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark);
}

void playerMove() {
    int row, col;
    do {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
    } while (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != ' ');
    board[row][col] = player;
}

void computerMove() {
    int row, col;
    // Simple AI logic: first, check if AI can win, else block the player
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (board[row][col] == ' ') {
                board[row][col] = computer;
                if (checkWin(computer)) return;
                board[row][col] = ' ';
            }
        }
    }

    // Block player's win
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (board[row][col] == ' ') {
                board[row][col] = player;
                if (checkWin(player)) {
                    board[row][col] = computer;
                    return;
                }
                board[row][col] = ' ';
            }
        }
    }

    // If no win or block, choose a random empty spot
    do {
        row = rand() % SIZE;
        col = rand() % SIZE;
    } while (board[row][col] != ' ');
    board[row][col] = computer;
}

int main() {
    srand(time(0));
    char playAgain;

    do {
        initializeBoard();
        bool gameover = false;

        while (!gameover) {
            printBoard();
            playerMove();
            if (checkWin(player)) {
                printBoard();
                printf("You win!\n");
                gameover = true;
                break;
            }
            if (isBoardFull()) {
                printBoard();
                printf("It's a draw!\n");
                gameover = true;
                break;
            }
            computerMove();
            if (checkWin(computer)) {
                printBoard();
                printf("Computer wins!\n");
                gameover = true;
                break;
            }
            if (isBoardFull()) {
                printBoard();
                printf("It's a draw!\n");
                gameover = true;
                break;
            }
        }

        printf("Play again? (y/n): ");
        scanf(" %c", &playAgain);

    } while (playAgain == 'y' || playAgain == 'Y');

    return 0;
}