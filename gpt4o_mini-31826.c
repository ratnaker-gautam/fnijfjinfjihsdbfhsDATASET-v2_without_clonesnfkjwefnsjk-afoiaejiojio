//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard);
void printBoard(const ChessBoard *chessBoard);
bool isMoveValid(const ChessBoard *chessBoard, int fromX, int fromY, int toX, int toY, int color);
bool makeMove(ChessBoard *chessBoard, int fromX, int fromY, int toX, int toY, int color);
bool isCheck(const ChessBoard *chessBoard, int color);
void aiMove(ChessBoard *chessBoard, int color);
int getBestMoveScore(ChessBoard *chessBoard, int depth, int color);
void copyBoard(const ChessBoard *source, ChessBoard *destination);

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    int currentPlayer = WHITE;
    int fromX, fromY, toX, toY;

    while (true) {
        printBoard(&chessBoard);
        if (currentPlayer == WHITE) {
            printf("Enter your move (fromX fromY toX toY): ");
            scanf("%d %d %d %d", &fromX, &fromY, &toX, &toY);
            if (!makeMove(&chessBoard, fromX, fromY, toX, toY, currentPlayer)) {
                printf("Invalid move. Try again.\n");
                continue;
            }
        } else {
            printf("AI is making a move...\n");
            aiMove(&chessBoard, currentPlayer);
        }

        // Check for check condition
        if (isCheck(&chessBoard, -currentPlayer)) {
            printf(currentPlayer == WHITE ? "White is in check!\n" : "Black is in check!\n");
        }

        // Toggle player
        currentPlayer = -currentPlayer;
    }

    return 0;
}

void initializeBoard(ChessBoard *chessBoard) {
    memset(chessBoard->board, EMPTY, sizeof(chessBoard->board));
    // Place pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[1][i] = WHITE;
        chessBoard->board[6][i] = BLACK;
    }
    // Place other pieces
    chessBoard->board[0][0] = chessBoard->board[0][7] = WHITE; // Rooks
    chessBoard->board[0][1] = chessBoard->board[0][6] = WHITE; // Knights
    chessBoard->board[0][2] = chessBoard->board[0][5] = WHITE; // Bishops
    chessBoard->board[0][3] = WHITE; // Queen
    chessBoard->board[0][4] = WHITE; // King

    chessBoard->board[7][0] = chessBoard->board[7][7] = BLACK; // Rooks
    chessBoard->board[7][1] = chessBoard->board[7][6] = BLACK; // Knights
    chessBoard->board[7][2] = chessBoard->board[7][5] = BLACK; // Bishops
    chessBoard->board[7][3] = BLACK; // Queen
    chessBoard->board[7][4] = BLACK; // King
}

void printBoard(const ChessBoard *chessBoard) {
    printf("\n   a b c d e f g h\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", 8 - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (chessBoard->board[row][col] == WHITE)
                printf("W ");
            else if (chessBoard->board[row][col] == BLACK)
                printf("B ");
            else
                printf(". ");
        }
        printf("\n");
    }
}

bool isMoveValid(const ChessBoard *chessBoard, int fromX, int fromY, int toX, int toY, int color) {
    // This function would check if the move is valid based on the rules of chess
    if (fromX < 0 || fromX >= BOARD_SIZE || fromY < 0 || fromY >= BOARD_SIZE ||
        toX < 0 || toX >= BOARD_SIZE || toY < 0 || toY >= BOARD_SIZE) {
        return false; // Out of bounds
    }
    if (chessBoard->board[fromY][fromX] != color) {
        return false; // Not your piece
    }
    return true; // Simplification
}

bool makeMove(ChessBoard *chessBoard, int fromX, int fromY, int toX, int toY, int color) {
    if (isMoveValid(chessBoard, fromX, fromY, toX, toY, color)) {
        chessBoard->board[toY][toX] = color;
        chessBoard->board[fromY][fromX] = EMPTY;
        return true;
    }
    return false;
}

bool isCheck(const ChessBoard *chessBoard, int color) {
    // Simplified check function
    return false; // Placeholder
}

void aiMove(ChessBoard *chessBoard, int color) {
    int bestScore = -1000;
    int bestX = -1, bestY = -1, bestToX = -1, bestToY = -1;

    for (int fromY = 0; fromY < BOARD_SIZE; fromY++) {
        for (int fromX = 0; fromX < BOARD_SIZE; fromX++) {
            if (chessBoard->board[fromY][fromX] == color) {
                for (int toY = 0; toY < BOARD_SIZE; toY++) {
                    for (int toX = 0; toX < BOARD_SIZE; toX++) {
                        if (makeMove(chessBoard, fromX, fromY, toX, toY, color)) {
                            int score = getBestMoveScore(chessBoard, 3, -color);
                            if (score > bestScore) {
                                bestScore = score;
                                bestX = fromX;
                                bestY = fromY;
                                bestToX = toX;
                                bestToY = toY;
                            }
                            chessBoard->board[toY][toX] = EMPTY;
                            chessBoard->board[fromY][fromX] = color;
                        }
                    }
                }
            }
        }
    }

    if (bestX != -1) {
        makeMove(chessBoard, bestX, bestY, bestToX, bestToY, color);
        printf("AI moves from (%d, %d) to (%d, %d)\n", bestX, bestY, bestToX, bestToY);
    }
}

int getBestMoveScore(ChessBoard *chessBoard, int depth, int color) {
    if (depth == 0) {
        return 0; // Simplified, returns score
    }
    int bestScore = -1000;

    for (int fromY = 0; fromY < BOARD_SIZE; fromY++) {
        for (int fromX = 0; fromX < BOARD_SIZE; fromX++) {
            if (chessBoard->board[fromY][fromX] == color) {
                for (int toY = 0; toY < BOARD_SIZE; toY++) {
                    for (int toX = 0; toX < BOARD_SIZE; toX++) {
                        if (makeMove(chessBoard, fromX, fromY, toX, toY, color)) {
                            int score = -getBestMoveScore(chessBoard, depth - 1, -color);
                            bestScore = (score > bestScore) ? score : bestScore;
                            chessBoard->board[toY][toX] = EMPTY;
                            chessBoard->board[fromY][fromX] = color;
                        }
                    }
                }
            }
        }
    }
    return bestScore;
}

void copyBoard(const ChessBoard *source, ChessBoard *destination) {
    memcpy(destination->board, source->board, sizeof(source->board));
}