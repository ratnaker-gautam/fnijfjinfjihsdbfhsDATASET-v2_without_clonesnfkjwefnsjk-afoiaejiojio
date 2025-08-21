//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define PLAYER 'X'
#define AI 'O'
#define EMPTY ' '

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
int isMovesLeft(char board[SIZE][SIZE]);
int evaluateBoard(char board[SIZE][SIZE]);
int minimax(char board[SIZE][SIZE], int depth, int isMax);
int findBestMove(char board[SIZE][SIZE]);
void makeMove(char board[SIZE][SIZE], int row, int col, char player);
int isValidMove(char board[SIZE][SIZE], int row, int col);
void playGame();

int main() {
    printf("=== Welcome to Futuristic Tic Tac Toe ===\n");
    playGame();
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
    printf("\nCurrent Board:\n");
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

int evaluateBoard(char board[SIZE][SIZE]) {
    // Check rows, columns, and diagonals for a winning state
    for (int row = 0; row < SIZE; row++) {
        if (board[row][0] == board[row][1] && board[row][1] == board[row][2]) {
            if (board[row][0] == PLAYER) return -10;
            else if (board[row][0] == AI) return 10;
        }
    }

    for (int col = 0; col < SIZE; col++) {
        if (board[0][col] == board[1][col] && board[1][col] == board[2][col]) {
            if (board[0][col] == PLAYER) return -10;
            else if (board[0][col] == AI) return 10;
        }
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == PLAYER) return -10;
        else if (board[0][0] == AI) return 10;
    }

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == PLAYER) return -10;
        else if (board[0][2] == AI) return 10;
    }

    return 0;
}

int isMovesLeft(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) return 1;
        }
    }
    return 0;
}

int minimax(char board[SIZE][SIZE], int depth, int isMax) {
    int score = evaluateBoard(board);

    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    if (!isMovesLeft(board)) return 0;

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    best = (best > minimax(board, depth + 1, !isMax)) ? best : minimax(board, depth + 1, !isMax);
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
                    best = (best < minimax(board, depth + 1, !isMax)) ? best : minimax(board, depth + 1, !isMax);
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

int findBestMove(char board[SIZE][SIZE]) {
    int bestVal = -1000;
    int row = -1, col = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveVal = minimax(board, 0, 0);
                board[i][j] = EMPTY;
                if (moveVal > bestVal) {
                    row = i;
                    col = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    return row * SIZE + col;
}

void makeMove(char board[SIZE][SIZE], int row, int col, char player) {
    if (isValidMove(board, row, col)) {
        board[row][col] = player;
    } else {
        printf("Invalid move!\n");
    }
}

int isValidMove(char board[SIZE][SIZE], int row, int col) {
    return (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == EMPTY);
}

void playGame() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    int playerRow, playerCol, bestMove;

    while (isMovesLeft(board)) {
        printBoard(board);
        printf("Enter your move (row and column): ");
        scanf("%d %d", &playerRow, &playerCol);
        makeMove(board, playerRow - 1, playerCol - 1, PLAYER);

        if (!isMovesLeft(board) || evaluateBoard(board) != 0) break;

        bestMove = findBestMove(board);
        makeMove(board, bestMove / SIZE, bestMove % SIZE, AI);
        if (evaluateBoard(board) != 0) break;
    }

    printBoard(board);
    int result = evaluateBoard(board);
    if (result == 10) {
        printf("AI Wins! Better luck next time, human.\n");
    } else if (result == -10) {
        printf("You Wins! Victory is yours!\n");
    } else {
        printf("It's a Draw! Well played.\n");
    }
}