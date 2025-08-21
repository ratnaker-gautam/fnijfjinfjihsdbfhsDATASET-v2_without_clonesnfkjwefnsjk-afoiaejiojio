//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3
#define PLAYER_X 'X'
#define PLAYER_O 'O'
#define EMPTY ' '

char board[SIZE][SIZE];
char currentPlayer;
bool gameOver;

// Function Prototypes
void initializeBoard();
void printBoard();
bool isMoveValid(int row, int col);
void makeMove(int row, int col);
bool checkWin(char player);
bool isBoardFull();
int minimax(int depth, bool isMaximizing);
int bestMove();
void switchPlayer();
void playGame();

int main() {
    printf("Welcome to Futuristic Tic Tac Toe!\n");
    playGame();
    return 0;
}

void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
    currentPlayer = PLAYER_X; // Player X starts
    gameOver = false;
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

bool isMoveValid(int row, int col) {
    return (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY);
}

void makeMove(int row, int col) {
    board[row][col] = currentPlayer;
}

bool checkWin(char player) {
    // Check rows, columns, and diagonals
    for (int i = 0; i < SIZE; i++) {
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player)) {
            return true;
        }
    }
    return (board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
           (board[0][2] == player && board[1][1] == player && board[2][0] == player);
}

bool isBoardFull() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return false;
        }
    }
    return true;
}

int minimax(int depth, bool isMaximizing) {
    if (checkWin(PLAYER_O)) return 10 - depth;
    if (checkWin(PLAYER_X)) return depth - 10;
    if (isBoardFull()) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (isMoveValid(i, j)) {
                    makeMove(i, j);
                    int score = minimax(depth + 1, false);
                    board[i][j] = EMPTY;
                    if (score > bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (isMoveValid(i, j)) {
                    makeMove(i, j);
                    int score = minimax(depth + 1, true);
                    board[i][j] = EMPTY;
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

int bestMove() {
    int bestScore = -1000;
    int moveRow = -1;
    int moveCol = -1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (isMoveValid(i, j)) {
                makeMove(i, j);
                int score = minimax(0, false);
                board[i][j] = EMPTY;
                if (score > bestScore) {
                    bestScore = score;
                    moveRow = i;
                    moveCol = j;
                }
            }
        }
    }
    return moveRow * SIZE + moveCol;
}

void switchPlayer() {
    currentPlayer = (currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
}

void playGame() {
    initializeBoard();
    while (!gameOver) {
        printBoard();
        if (currentPlayer == PLAYER_X) {
            int row, col;
            printf("Player X's turn. Enter row and column (0-2): ");
            scanf("%d %d", &row, &col);
            if (isMoveValid(row, col)) {
                makeMove(row, col);
            } else {
                printf("Invalid move, try again.\n");
                continue;
            }
        } else {
            printf("AI O's turn...\n");
            int move = bestMove();
            makeMove(move / SIZE, move % SIZE);
        }
        if (checkWin(currentPlayer)) {
            printBoard();
            printf("Player %c wins!\n", currentPlayer);
            gameOver = true;
        } else if (isBoardFull()) {
            printBoard();
            printf("It's a draw!\n");
            gameOver = true;
        }
        switchPlayer();
    }
}