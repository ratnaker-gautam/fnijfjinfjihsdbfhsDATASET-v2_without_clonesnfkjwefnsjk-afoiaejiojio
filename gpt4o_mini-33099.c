//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    const char *initialPosition[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(chessBoard->board[i], initialPosition[i], BOARD_SIZE);
    }
}

void printBoard(const ChessBoard *chessBoard) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            putchar(chessBoard->board[i][j]);
            putchar(' ');
        }
        putchar('\n');
    }
}

int isValidMove(const ChessBoard *chessBoard, int startX, int startY, int endX, int endY) {
    // Simplified movement validation
    char piece = chessBoard->board[startX][startY];
    if (piece == '.' || startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }
    // Allow basic movement for pawns and other pieces (not fully implemented)
    return 1;
}

void makeMove(ChessBoard *chessBoard, int startX, int startY, int endX, int endY) {
    chessBoard->board[endX][endY] = chessBoard->board[startX][startY];
    chessBoard->board[startX][startY] = '.';
}

int evaluateBoard(const ChessBoard *chessBoard) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = chessBoard->board[i][j];
            if (piece >= 'A' && piece <= 'Z') {
                score += 1; // Simplified evaluation for example
            } else if (piece >= 'a' && piece <= 'z') {
                score -= 1;
            }
        }
    }
    return score;
}

int minimax(ChessBoard *chessBoard, int depth, int isMaximizing) {
    if (depth == 0) {
        return evaluateBoard(chessBoard);
    }

    if (isMaximizing) {
        int maxEval = -1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (isValidMove(chessBoard, i, j, x, y)) {
                            makeMove(chessBoard, i, j, x, y);
                            int eval = minimax(chessBoard, depth - 1, 0);
                            chessBoard->board[i][j] = chessBoard->board[x][y];
                            chessBoard->board[x][y] = '.';
                            if (eval > maxEval) {
                                maxEval = eval;
                            }
                        }
                    }
                }
            }
        }
        return maxEval;
    } else {
        int minEval = 1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                for (int x = 0; x < BOARD_SIZE; x++) {
                    for (int y = 0; y < BOARD_SIZE; y++) {
                        if (isValidMove(chessBoard, i, j, x, y)) {
                            makeMove(chessBoard, i, j, x, y);
                            int eval = minimax(chessBoard, depth - 1, 1);
                            chessBoard->board[i][j] = chessBoard->board[x][y];
                            chessBoard->board[x][y] = '.';
                            if (eval < minEval) {
                                minEval = eval;
                            }
                        }
                    }
                }
            }
        }
        return minEval;
    }
}

void aiMove(ChessBoard *chessBoard) {
    int bestEval = -1000;
    int bestMove[4] = {0};

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            for (int x = 0; x < BOARD_SIZE; x++) {
                for (int y = 0; y < BOARD_SIZE; y++) {
                    if (isValidMove(chessBoard, i, j, x, y)) {
                        makeMove(chessBoard, i, j, x, y);
                        int eval = minimax(chessBoard, 3, 0);
                        chessBoard->board[i][j] = chessBoard->board[x][y];
                        chessBoard->board[x][y] = '.';
                        if (eval > bestEval) {
                            bestEval = eval;
                            bestMove[0] = i;
                            bestMove[1] = j;
                            bestMove[2] = x;
                            bestMove[3] = y;
                        }
                    }
                }
            }
        }
    }

    makeMove(chessBoard, bestMove[0], bestMove[1], bestMove[2], bestMove[3]);
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    
    while (1) {
        printBoard(&chessBoard);
        printf("Enter your move (e.g. e2 e4): ");
        char input[10];
        fgets(input, sizeof(input), stdin);
        int startX = 8 - (input[1] - '0');
        int startY = input[0] - 'a';
        int endX = 8 - (input[4] - '0');
        int endY = input[3] - 'a';

        if (isValidMove(&chessBoard, startX, startY, endX, endY)) {
            makeMove(&chessBoard, startX, startY, endX, endY);
            aiMove(&chessBoard);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}