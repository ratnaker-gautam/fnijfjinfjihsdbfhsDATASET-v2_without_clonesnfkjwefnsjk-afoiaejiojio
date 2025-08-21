//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define WHITE 'W'
#define BLACK 'B'

char board[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
    memset(board, EMPTY, sizeof(board));
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i] = WHITE;
        board[6][i] = BLACK;
    }
}

void printBoard() {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

int isMoveValid(int startX, int startY, int endX, int endY, char player) {
    // Simplified movement rules: just check if destination is empty or occupied by enemy
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) return 0;
    if (board[endX][endY] == EMPTY || board[endX][endY] != player) return 1;
    return 0;
}

void makeMove(int startX, int startY, int endX, int endY) {
    board[endX][endY] = board[startX][startY];
    board[startX][startY] = EMPTY;
}

void undoMove(int startX, int startY, int endX, int endY, char piece) {
    board[startX][startY] = board[endX][endY];
    board[endX][endY] = piece;
}

int evaluateBoard() {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == WHITE) score++;
            if (board[i][j] == BLACK) score--;
        }
    }
    return score;
}

int minimax(int depth, int isMaximizing, int alpha, int beta) {
    int evaluation = evaluateBoard();
    if (depth == 0 || abs(evaluation) > 10) return evaluation;

    if (isMaximizing) {
        int maxEval = -9999;
        for (int x = 0; x < BOARD_SIZE; x++) {
            for (int y = 0; y < BOARD_SIZE; y++) {
                if (board[x][y] == WHITE) {
                    for (int destX = 0; destX < BOARD_SIZE; destX++) {
                        for (int destY = 0; destY < BOARD_SIZE; destY++) {
                            if (isMoveValid(x, y, destX, destY, WHITE)) {
                                char temp = board[destX][destY];
                                makeMove(x, y, destX, destY);
                                int eval = minimax(depth - 1, 0, alpha, beta);
                                undoMove(destX, destY, x, y, temp);
                                maxEval = (eval > maxEval) ? eval : maxEval;
                                alpha = (alpha > eval) ? alpha : eval;
                                if (beta <= alpha) break;
                            }
                        }
                    }
                }
            }
        }
        return maxEval;
    } else {
        int minEval = 9999;
        for (int x = 0; x < BOARD_SIZE; x++) {
            for (int y = 0; y < BOARD_SIZE; y++) {
                if (board[x][y] == BLACK) {
                    for (int destX = 0; destX < BOARD_SIZE; destX++) {
                        for (int destY = 0; destY < BOARD_SIZE; destY++) {
                            if (isMoveValid(x, y, destX, destY, BLACK)) {
                                char temp = board[destX][destY];
                                makeMove(x, y, destX, destY);
                                int eval = minimax(depth - 1, 1, alpha, beta);
                                undoMove(destX, destY, x, y, temp);
                                minEval = (eval < minEval) ? eval : minEval;
                                beta = (beta < eval) ? beta : eval;
                                if (beta <= alpha) break;
                            }
                        }
                    }
                }
            }
        }
        return minEval;
    }
}

int main() {
    initializeBoard();
    printBoard();

    int depth = 3;  // Set search depth
    printf("Evaluating best move...\n");
    int score = minimax(depth, 1, -9999, 9999);
    printf("Board score: %d\n", score);
    
    return 0;
}