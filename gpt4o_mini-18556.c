//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3           // Size of the grid
#define EMPTY ' '        // Represents an empty cell
#define PLAYER_1 'X'     // Player 1's symbol
#define PLAYER_2 'O'     // Player 2's symbol

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
int isBoardFull(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE], char player);
void printResult(int winner);

int main() {
    char board[SIZE][SIZE];
    int winner = 0;

    initializeBoard(board);

    printf("Welcome to Tic Tac Toe!\n");
    printBoard(board);

    for (int turn = 0; turn < SIZE * SIZE; turn++) {
        if (turn % 2 == 0) {
            playerMove(board, PLAYER_1);
        } else {
            playerMove(board, PLAYER_2);
        }
        printBoard(board);
        winner = checkWin(board);
        if (winner != 0) {
            break;
        }
    }

    printResult(winner);
    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            for (int k = 0; k < SIZE * 4 - 1; k++) printf("-");
            printf("\n");
        }
    }
    printf("\n");
}

int checkWin(char board[SIZE][SIZE]) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) ||
            (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY)) {
            return board[i][(i == 0 || i == 1) ? 0 : 2] == PLAYER_1 ? 1 : 2;
        }
    }

    // Check diagonals
    if ((board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) ||
        (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY)) {
        return board[1][1] == PLAYER_1 ? 1 : 2;
    }

    return 0; // No winner yet
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0; // At least one empty space
        }
    }
    return 1; // No empty spaces
}

void playerMove(char board[SIZE][SIZE], char player) {
    int row, column;

    while (1) {
        printf("Player %c, enter your move (row and column): ", player);
        scanf("%d %d", &row, &column);
        row--; // Adjust for 0-based index
        column--;

        if (row >= 0 && row < SIZE && column >= 0 && column < SIZE && board[row][column] == EMPTY) {
            board[row][column] = player;
            break;
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

void printResult(int winner) {
    if (winner == 0) {
        printf("It's a draw!\n");
    } else {
        printf("Player %d wins!\n", winner);
    }
}