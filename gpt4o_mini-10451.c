//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

char board[3][3];

void initializeBoard() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void displayBoard() {
    printf("Current Board:\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
}

int isWinner(char player) {
    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) || 
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1;
        }
    }
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) || 
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1;
    }
    return 0;
}

int isBoardFull() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                return 0;
            }
        }
    }
    return 1;
}

void playerMove() {
    int row, col;
    do {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        row--; col--; // adjust for 0-indexed array
    } while (row < 0 || row >= 3 || col < 0 || col >= 3 || board[row][col] != EMPTY);
    board[row][col] = PLAYER;
}

int minimax(int depth, int isMaximizing) {
    if (isWinner(AI)) return 10 - depth;
    if (isWinner(PLAYER)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                    if (score > bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

void aiMove() {
    int bestScore = -1000, moveRow = -1, moveCol = -1;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(0, 0);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }

    board[moveRow][moveCol] = AI;
    printf("AI played at (%d, %d)\n", moveRow + 1, moveCol + 1);
}

int main() {
    printf("Welcome to Tic Tac Toe!\n");
    initializeBoard();
    
    while (1) {
        displayBoard();
        playerMove();
        if (isWinner(PLAYER)) {
            displayBoard();
            printf("Congratulations! You win!\n");
            break;
        }
        if (isBoardFull()) {
            displayBoard();
            printf("It's a draw!\n");
            break;
        }

        aiMove();
        if (isWinner(AI)) {
            displayBoard();
            printf("AI wins! Better luck next time!\n");
            break;
        }
        if (isBoardFull()) {
            displayBoard();
            printf("It's a draw!\n");
            break;
        }
    }
    return 0;
}