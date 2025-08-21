//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

// Function declarations
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int evaluateBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int minimax(char board[BOARD_SIZE][BOARD_SIZE], int depth, int isMaximizing);
int checkWin(char board[BOARD_SIZE][BOARD_SIZE]);
void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol);
int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol);
void getBestMove(char board[BOARD_SIZE][BOARD_SIZE]);

// Main function
int main() {
    char board[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(board);
    printBoard(board);

    while (1) {
        printf("Your move! (format: row col row col): ");
        int fromRow, fromCol, toRow, toCol;
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

        if (isValidMove(board, fromRow, fromCol, toRow, toCol)) {
            makeMove(board, fromRow, fromCol, toRow, toCol);
            printBoard(board);
            if (checkWin(board)) {
                printf("Congratulations! You win!\n");
                break;
            }
            printf("AI is thinking...\n");
            getBestMove(board);
            printBoard(board);
            if (checkWin(board)) {
                printf("AI wins! Better luck next time!\n");
                break;
            }
        } else {
            printf("Invalid move, try again!\n");
        }
    }
    return 0;
}

// Function to initialize the chess board
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    const char* initialConfiguration[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "        ",
        "        ",
        "        ",
        "        ",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(board[i], initialConfiguration[i]);
    }
}

// Function to print the chess board
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to evaluate the chess board
int evaluateBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = board[i][j];
            if (piece >= 'A' && piece <= 'Z') score += 1; // Simple Score for AI
            if (piece >= 'a' && piece <= 'z') score -= 1; // Simple Score for Player
        }
    }
    return score;
}

// Minimax algorithm for the AI
int minimax(char board[BOARD_SIZE][BOARD_SIZE], int depth, int isMaximizing) {
    int score = evaluateBoard(board);
    if (score != 0) return score;

    if (depth == 0) return 0;

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                // Simulate possible moves
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (isValidMove(board, i, j, x, y)) {
                            char temp[BOARD_SIZE][BOARD_SIZE];
                            memcpy(temp, board, sizeof(temp));
                            makeMove(temp, i, j, x, y);
                            int score = minimax(temp, depth - 1, 0);
                            bestScore = score > bestScore ? score : bestScore;
                        }
                    }
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                // Simulate possible moves
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (isValidMove(board, i, j, x, y)) {
                            char temp[BOARD_SIZE][BOARD_SIZE];
                            memcpy(temp, board, sizeof(temp));
                            makeMove(temp, i, j, x, y);
                            int score = minimax(temp, depth - 1, 1);
                            bestScore = score < bestScore ? score : bestScore;
                        }
                    }
                }
            }
        }
        return bestScore;
    }
}

// Function to get the best move for the AI
void getBestMove(char board[BOARD_SIZE][BOARD_SIZE]) {
    int bestValue = -1000;
    int bestMove[4] = {-1, -1, -1, -1};

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            for (int x = 0; x < BOARD_SIZE; x++) {
                for (int y = 0; y < BOARD_SIZE; y++) {
                    if (isValidMove(board, i, j, x, y)) {
                        char temp[BOARD_SIZE][BOARD_SIZE];
                        memcpy(temp, board, sizeof(temp));
                        makeMove(temp, i, j, x, y);
                        int moveValue = minimax(temp, 3, 0);
                        if (moveValue > bestValue) {
                            bestValue = moveValue;
                            bestMove[0] = i; bestMove[1] = j; bestMove[2] = x; bestMove[3] = y;
                        }
                    }
                }
            }
        }
    }
    if (bestMove[0] != -1) {
        makeMove(board, bestMove[0], bestMove[1], bestMove[2], bestMove[3]);
        printf("AI moves from (%d, %d) to (%d, %d)\n", bestMove[0], bestMove[1], bestMove[2], bestMove[3]);
    }
}

// Function to check if there's a win
int checkWin(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Simple check for winner (Can be improved)
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 'K') return 0; // If Player king is present, not won
            if (board[i][j] == 'k') return 1; // If AI king is absent, AI lost
        }
    }
    return -1; // No one won yet
}

// Function to make a move on the board
void makeMove(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol) {
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = ' ';
}

// Function to check if a move is valid (basic check)
int isValidMove(char board[BOARD_SIZE][BOARD_SIZE], int fromRow, int fromCol, int toRow, int toCol) {
    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    if (board[toRow][toCol] != ' ' && (board[toRow][toCol] >= 'A' && board[toRow][toCol] <= 'Z')) {
        return 0; // Cannot capture own piece
    }
    return 1; // Valid move
}