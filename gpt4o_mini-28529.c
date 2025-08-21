//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

char board[SIZE][SIZE]; // Game board
char player = 'X'; // Player's marker
char computer = 'O'; // Computer's marker

void initializeBoard() {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            board[i][j] = ' ';
}

void printBoard() {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

bool isWinner(char mark) {
    // Check horizontal, vertical and diagonal lines for a winner
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) ||
            (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark)) {
            return true;
        }
    }
    return (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) ||
           (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark);
}

bool isBoardFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

void playerMove() {
    int row, col;
    while (true) {
        printf("Enter your move (row and column 0-2 separated by space): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == ' ') {
            board[row][col] = player;
            break;
        } else {
            printf("Invalid move. Try again!\n");
        }
    }
}

int minimax(int depth, bool isMax) {
    if (isWinner(computer)) return 10 - depth;
    if (isWinner(player)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMax) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = computer;
                    bestScore = (bestScore > minimax(depth + 1, false)) ? bestScore : minimax(depth + 1, false);
                    board[i][j] = ' ';
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = player;
                    bestScore = (bestScore < minimax(depth + 1, true)) ? bestScore : minimax(depth + 1, true);
                    board[i][j] = ' ';
                }
            }
        }
        return bestScore;
    }
}

void computerMove() {
    int bestScore = -1000;
    int moveRow = -1, moveCol = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == ' ') {
                board[i][j] = computer;
                int score = minimax(0, false);
                board[i][j] = ' ';
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    board[moveRow][moveCol] = computer;
    printf("Computer chose move: (%d, %d)\n", moveRow, moveCol);
}

int main() {
    initializeBoard();
    printf("Welcome to Tic Tac Toe!\n");
    printBoard();

    while (true) {
        playerMove();
        printBoard();
        if (isWinner(player)) {
            printf("Congratulations! You won!\n");
            break;
        }
        if (isBoardFull()) {
            printf("The game is a draw!\n");
            break;
        }

        computerMove();
        printBoard();
        if (isWinner(computer)) {
            printf("Computer wins! Better luck next time!\n");
            break;
        }
        if (isBoardFull()) {
            printf("The game is a draw!\n");
            break;
        }
    }
    return 0;
}