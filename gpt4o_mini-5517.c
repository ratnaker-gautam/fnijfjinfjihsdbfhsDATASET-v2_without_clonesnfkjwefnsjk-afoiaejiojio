//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '
#define SIZE 3

char board[SIZE][SIZE];

// Function prototypes
void initializeBoard();
void printBoard();
int checkWin(char sign);
int checkDraw();
void playerMove();
void aiMove();
int getBestMove();
int minimax(int depth, int isMaximizing);
void playGame();

int main() {
    playGame();
    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void printBoard() {
    printf("\n");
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

int checkWin(char sign) {
    // Check rows, columns and diagonals
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == sign && board[i][1] == sign && board[i][2] == sign) || 
            (board[0][i] == sign && board[1][i] == sign && board[2][i] == sign)) {
            return 1;
        }
    }
    if ((board[0][0] == sign && board[1][1] == sign && board[2][2] == sign) || 
        (board[0][2] == sign && board[1][1] == sign && board[2][0] == sign)) {
        return 1;
    }
    return 0;
}

int checkDraw() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 0;
        }
    }
    return 1;
}

void playerMove() {
    int x, y;
    while (1) {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &x, &y);
        if (x >= 0 && x < SIZE && y >= 0 && y < SIZE && board[x][y] == EMPTY) {
            board[x][y] = PLAYER;
            break;
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
}

void aiMove() {
    int move = getBestMove();
    board[move / SIZE][move % SIZE] = AI;
}

int getBestMove() {
    int bestVal = -1000;
    int bestMove = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI; // make the move
                int moveVal = minimax(0, 0); // evaluate the move
                board[i][j] = EMPTY; // undo the move
                if (moveVal > bestVal) {
                    bestMove = i * SIZE + j;
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

int minimax(int depth, int isMaximizing) {
    if (checkWin(AI)) return 10 - depth;
    if (checkWin(PLAYER)) return depth - 10;
    if (checkDraw()) return 0;

    if (isMaximizing) {
        int bestVal = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    bestVal = (bestVal > minimax(depth + 1, 0)) ? bestVal : minimax(depth + 1, 0);
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestVal;
    } else {
        int bestVal = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    bestVal = (bestVal < minimax(depth + 1, 1)) ? bestVal : minimax(depth + 1, 1);
                    board[i][j] = EMPTY;
                }
            }
        }
        return bestVal;
    }
}

void playGame() {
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

        aiMove();
        printBoard();
        if (checkWin(AI)) {
            printf("AI wins! Better luck next time!\n");
            break;
        }
        if (checkDraw()) {
            printf("It's a draw!\n");
            break;
        }
    }
}