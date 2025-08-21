//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define EMPTY ' '
#define PLAYER 'X'
#define AI 'O'

char board[SIZE][SIZE];
int moves;

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    moves = 0;
}

void printBoard() {
    printf("Current board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) {
                printf("|");
            }
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("---|---|---\n");
        }
    }
}

int checkWin(char player) {
    // Check rows and columns
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return 1;
        }
    }
    // Check diagonals
    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player)) {
        return 1;
    }
    return 0;
}

int checkDraw() {
    return moves == SIZE * SIZE;
}

void makeMove(int row, int col, char player) {
    board[row][col] = player;
    moves++;
}

void undoMove(int row, int col) {
    board[row][col] = EMPTY;
    moves--;
}

// Minimax algorithm to find the best move for AI
int minimax(int depth, int isMaximizing) {
    if (checkWin(AI)) return 10 - depth;
    if (checkWin(PLAYER)) return depth - 10;
    if (checkDraw()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    makeMove(i, j, AI);
                    int score = minimax(depth + 1, 0);
                    undoMove(i, j);
                    if (score > bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    makeMove(i, j, PLAYER);
                    int score = minimax(depth + 1, 1);
                    undoMove(i, j);
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

void bestMove() {
    int bestScore = -1000;
    int move[2] = {-1, -1};
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                makeMove(i, j, AI);
                int score = minimax(0, 0);
                undoMove(i, j);
                if (score > bestScore) {
                    bestScore = score;
                    move[0] = i;
                    move[1] = j;
                }
            }
        }
    }
    makeMove(move[0], move[1], AI);
}

void playerMove() {
    int row, col;
    while (1) {
        printf("Enter your move (row and column from 0 to 2): ");
        scanf("%d %d", &row, &col);
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
            printf("Invalid input! Please try again.\n");
            continue;
        }
        if (board[row][col] != EMPTY) {
            printf("Cell already taken! Please try again.\n");
            continue;
        }
        makeMove(row, col, PLAYER);
        break;
    }
}

int main() {
    initializeBoard();
    printBoard();

    while (1) {
        playerMove();
        printBoard();
        if (checkWin(PLAYER)) {
            printf("Congratulations! You win!\n");
            break;
        }
        if (checkDraw()) {
            printf("It's a draw!\n");
            break;
        }

        bestMove();
        printBoard();
        if (checkWin(AI)) {
            printf("AI wins! Better luck next time.\n");
            break;
        }
        if (checkDraw()) {
            printf("It's a draw!\n");
            break;
        }
    }
    return 0;
}