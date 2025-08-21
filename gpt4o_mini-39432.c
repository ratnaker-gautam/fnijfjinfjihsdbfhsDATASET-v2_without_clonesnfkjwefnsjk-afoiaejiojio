//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define PLAYER1 'X'
#define PLAYER2 'O'
#define EMPTY ' '

char board[3][3]; // 3x3 board
int movesLeft = 9;

void initializeBoard() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

int checkWin(char player) {
    for (int i = 0; i < 3; i++) {
        // Check rows and columns
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1; // player wins
        }
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1; // player wins
    }
    return 0; // no win
}

int minimax(int depth, char player) {
    if (checkWin(PLAYER1)) return 10 - depth; // maximize
    if (checkWin(PLAYER2)) return depth - 10; // minimize

    if (movesLeft == 0) return 0; // draw

    int bestScore = (player == PLAYER1) ? -1000 : 1000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = player;
                movesLeft--;

                int score = minimax(depth + 1, (player == PLAYER1) ? PLAYER2 : PLAYER1);

                board[i][j] = EMPTY; // undo move
                movesLeft++;

                if (player == PLAYER1) {
                    bestScore = (score > bestScore) ? score : bestScore; // max
                } else {
                    bestScore = (score < bestScore) ? score : bestScore; // min
                }
            }
        }
    }
    return bestScore;
}

void aiMove() {
    int bestMove[2] = {-1, -1};
    int bestScore = -1000;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = PLAYER1;
                movesLeft--;

                int score = minimax(0, PLAYER2);
                board[i][j] = EMPTY; // undo move
                movesLeft++;

                if (score > bestScore) {
                    bestScore = score;
                    bestMove[0] = i;
                    bestMove[1] = j;
                }
            }
        }
    }
    if (bestMove[0] != -1) {
        board[bestMove[0]][bestMove[1]] = PLAYER1;
        movesLeft--;
    }
}

void playerMove() {
    int row, col;
    while (1) {
        printf("Enter row (0, 1, 2) and column (0, 1, 2): ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < 3 && col >= 0 && col < 3 && board[row][col] == EMPTY) {
            board[row][col] = PLAYER2;
            movesLeft--;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int main() {
    initializeBoard();
    printf("Welcome to Tic Tac Toe!\n");
    printBoard();
    
    while (movesLeft > 0) {
        playerMove();
        if (checkWin(PLAYER2)) {
            printBoard();
            printf("Player O wins!\n");
            return 0;
        }
        if (movesLeft == 0) {
            break;
        }
        
        aiMove();
        printBoard();
        if (checkWin(PLAYER1)) {
            printf("Player X wins!\n");
            return 0;
        }
    }
    
    printBoard();
    printf("It's a draw!\n");
    return 0;
}