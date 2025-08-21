//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

char board[3][3];
char currentPlayer;

void initializeBoard() {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

int isWinner(char player) {
    // Check rows, columns and diagonals for winning condition
    for (int i = 0; i < 3; ++i) {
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
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == EMPTY) return 0;
        }
    }
    return 1;
}

void playerMove() {
    int row, col;
    printf("Enter your move (row and column): ");
    while (1) {
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            board[row][col] = PLAYER;
            break;
        } else {
            printf("Invalid move! Try again: ");
        }
    }
}

int minimax(int depth, char player) {
    if (isWinner(AI)) return 10 - depth;
    if (isWinner(PLAYER)) return depth - 10;
    if (isBoardFull()) return 0;

    if (player == AI) {
        int bestScore = -1000;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int score = minimax(depth + 1, PLAYER);
                    board[i][j] = EMPTY;
                    if (score > bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int score = minimax(depth + 1, AI);
                    board[i][j] = EMPTY;
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

void aiMove() {
    int bestScore = -1000;
    int moveRow = -1;
    int moveCol = -1;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int score = minimax(0, PLAYER);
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
    printf("AI has deduced a perplexing move at (%d, %d).\n", moveRow, moveCol);
}

int main() {
    printf("Welcome to the Game of Tic Tac Toe, dear Watson!\n");
    initializeBoard();
    
    while (1) {
        printBoard();
        playerMove();
        if (isWinner(PLAYER)) {
            printBoard();
            printf("Elementary, my dear Watson! You've won!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("Ah! A draw, just as I suspected!\n");
            break;
        }
        
        aiMove();
        if (isWinner(AI)) {
            printBoard();
            printf("The game concludes, with the AI playing its trump card: victory!\n");
            break;
        }
        if (isBoardFull()) {
            printBoard();
            printf("Ah! A draw, just as I suspected!\n");
            break;
        }
    }

    return 0;
}