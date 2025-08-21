//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: excited
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 8

// Define piece symbols
#define EMPTY ' '
#define PAWN 'P'
#define KNIGHT 'N'
#define BISHOP 'B'
#define ROOK 'R'
#define QUEEN 'Q'
#define KING 'K'

// Piece colors
#define WHITE 'W'
#define BLACK 'B'

// Define the chessboard structure
typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char turn;
} ChessBoard;

// Function declarations
void initializeBoard(ChessBoard *chess);
void printBoard(ChessBoard *chess);
bool isMoveValid(ChessBoard *chess, int startX, int startY, int endX, int endY);
bool makeMove(ChessBoard *chess, int startX, int startY, int endX, int endY);
void switchTurn(ChessBoard *chess);
void aiMove(ChessBoard *chess);
int evaluateBoard(ChessBoard *chess);
int minimax(ChessBoard *chess, int depth, bool maximizingPlayer);

int main() {
    ChessBoard chess;
    initializeBoard(&chess);
    
    printf("Welcome to the Exciting Chess AI Game!\n");
    printBoard(&chess);
    
    while (true) {
        if (chess.turn == WHITE) {
            int startX, startY, endX, endY;
            printf("Enter your move (startX startY endX endY): ");
            scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
            
            if (!makeMove(&chess, startX, startY, endX, endY)) {
                printf("Invalid move! Try again.\n");
                continue;
            }
        } else {
            printf("AI is making its move...\n");
            aiMove(&chess);
        }
        printBoard(&chess);
        switchTurn(&chess);
    }

    return 0;
}

void initializeBoard(ChessBoard *chess) {
    char initial[8][8] = {
        { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK },
        { PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY, EMPTY },
        { PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN, PAWN },
        { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK }
    };

    memcpy(chess->board, initial, sizeof(initial));
    chess->turn = WHITE;
}

void printBoard(ChessBoard *chess) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chess->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isMoveValid(ChessBoard *chess, int startX, int startY, int endX, int endY) {
    // Simple bounds checking and empty/same piece checking 
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return false;
    }

    char piece = chess->board[startX][startY];
    char target = chess->board[endX][endY];

    // Check if moving onto same color
    if ((piece == EMPTY) || (target != EMPTY && (piece > 0) == (target > 0))) {
        return false;
    }
    
    // Here you would add logic specific to the piece's legal moves
    // But we'll simplify for now and say all moves are valid for this demo
    return true;
}

bool makeMove(ChessBoard *chess, int startX, int startY, int endX, int endY) {
    if (!isMoveValid(chess, startX, startY, endX, endY)) {
        return false;
    }

    chess->board[endX][endY] = chess->board[startX][startY];
    chess->board[startX][startY] = EMPTY;
    return true;
}

void switchTurn(ChessBoard *chess) {
    chess->turn = (chess->turn == WHITE) ? BLACK : WHITE;
}

void aiMove(ChessBoard *chess) {
    // You can improve this AI by implementing a better decision-making process
    int bestValue = -10000;
    int bestMoveStartX = -1, bestMoveStartY = -1, bestMoveEndX = -1, bestMoveEndY = -1;

    for (int startX = 0; startX < BOARD_SIZE; startX++) {
        for (int startY = 0; startY < BOARD_SIZE; startY++) {
            for (int endX = 0; endX < BOARD_SIZE; endX++) {
                for (int endY = 0; endY < BOARD_SIZE; endY++) {
                    if (makeMove(chess, startX, startY, endX, endY)) {
                        int boardValue = evaluateBoard(chess);
                        if (boardValue > bestValue) {
                            bestValue = boardValue;
                            bestMoveStartX = startX;
                            bestMoveStartY = startY;
                            bestMoveEndX = endX;
                            bestMoveEndY = endY;
                        }
                        // Undo the move
                        chess->board[startX][startY] = chess->board[endX][endY];
                        chess->board[endX][endY] = EMPTY;
                    }
                }
            }
        }
    }
    if (bestMoveStartX != -1 && bestMoveEndX != -1) {
        makeMove(chess, bestMoveStartX, bestMoveStartY, bestMoveEndX, bestMoveEndY);
        printf("AI moves from (%d, %d) to (%d, %d)\n", bestMoveStartX, bestMoveStartY, bestMoveEndX, bestMoveEndY);
    }
}

int evaluateBoard(ChessBoard *chess) {
    // This method computes the board's score based on a simple evaluation
    // Here you could implement a deep scoring mechanism
    int score = 0;
    for (int x = 0; x < BOARD_SIZE; x++) {
        for (int y = 0; y < BOARD_SIZE; y++) {
            char piece = chess->board[x][y];
            if (piece != EMPTY) {
                score += (piece == PAWN) ? 1 : 10; // Simplified scoring system
            }
        }
    }
    return score;
}