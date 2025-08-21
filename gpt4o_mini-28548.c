//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: peaceful
#include <stdio.h>

#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'
#define SIZE 3

void printBoard(char board[SIZE][SIZE]) {
    printf("\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---+---+---\n");
        }
    }
    printf("\n");
}

int checkWinner(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != EMPTY) {
            return (board[i][0] == PLAYER) ? 1 : 2;
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != EMPTY) {
            return (board[0][i] == PLAYER) ? 1 : 2;
        }
    }
    
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != EMPTY) {
        return (board[0][0] == PLAYER) ? 1 : 2;
    }
    
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != EMPTY) {
        return (board[0][2] == PLAYER) ? 1 : 2;
    }
    
    return 0; // No winner yet
}

int isBoardFull(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                return 0; // The board is not full
            }
        }
    }
    return 1; // The board is full
}

void playerMove(char board[SIZE][SIZE]) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move. Try again!\n");
        }
    }
}

int minimax(char board[SIZE][SIZE], int depth, int isMax) {
    int score = checkWinner(board);
    if (score == 1) return -10 + depth; // Player wins
    if (score == 2) return 10 - depth;  // AI wins
    if (isBoardFull(board)) return 0;   // Draw

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best = (best > minimax(board, depth + 1, 0)) ? best : minimax(board, depth + 1, 0);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    best = (best < minimax(board, depth + 1, 1)) ? best : minimax(board, depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

void aiMove(char board[SIZE][SIZE]) {
    int bestValue = -1000;
    int bestRow = -1, bestCol = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveValue = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (moveValue > bestValue) {
                    bestRow = i;
                    bestCol = j;
                    bestValue = moveValue;
                }
            }
        }
    }

    board[bestRow][bestCol] = AI;
    printf("AI has made its move at (%d, %d)\n", bestRow, bestCol);
}

int main() {
    char board[SIZE][SIZE] = {{EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}, {EMPTY, EMPTY, EMPTY}};
    int winner = 0;

    printf("Welcome to the peaceful game of Tic Tac Toe!\n");
    printBoard(board);

    while (winner == 0 && !isBoardFull(board)) {
        playerMove(board);
        printBoard(board);
        winner = checkWinner(board);
        if (winner != 0) break;

        aiMove(board);
        printBoard(board);
        winner = checkWinner(board);
    }

    if (winner == 1) {
        printf("Congratulations! You win!\n");
    } else if (winner == 2) {
        printf("AI wins! Better luck next time!\n");
    } else {
        printf("It's a draw! Such a peaceful resolution!\n");
    }

    return 0;
}