//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8

// Define the chess pieces
typedef enum {
    EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING
} PieceType;

typedef struct {
    PieceType type;
    bool isWhite;
} Piece;

typedef struct {
    Piece *board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *board);
void printBoard(ChessBoard *board);
bool validateMove(ChessBoard *board, int startX, int startY, int endX, int endY);
bool makeMove(ChessBoard *board, int startX, int startY, int endX, int endY);
bool isGameOver(ChessBoard *board);

int main() {
    ChessBoard board;
    initializeBoard(&board);
    printBoard(&board);
    
    while (!isGameOver(&board)) {
        int startX, startY, endX, endY;
        printf("Enter your move (startX startY endX endY): ");
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
        if (!makeMove(&board, startX, startY, endX, endY)) {
            printf("Invalid move, try again.\n");
        } else {
            printBoard(&board);
        }
    }
    
    printf("Game over!\n");
    return 0;
}

void initializeBoard(ChessBoard *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->board[i][j] = NULL;
        }
    }
    
    // Place white pieces
    board->board[0][0] = malloc(sizeof(Piece)); board->board[0][0]->type = ROOK; board->board[0][0]->isWhite = true;
    board->board[0][1] = malloc(sizeof(Piece)); board->board[0][1]->type = KNIGHT; board->board[0][1]->isWhite = true;
    board->board[0][2] = malloc(sizeof(Piece)); board->board[0][2]->type = BISHOP; board->board[0][2]->isWhite = true;
    board->board[0][3] = malloc(sizeof(Piece)); board->board[0][3]->type = QUEEN; board->board[0][3]->isWhite = true;
    board->board[0][4] = malloc(sizeof(Piece)); board->board[0][4]->type = KING; board->board[0][4]->isWhite = true;
    board->board[0][5] = malloc(sizeof(Piece)); board->board[0][5]->type = BISHOP; board->board[0][5]->isWhite = true;
    board->board[0][6] = malloc(sizeof(Piece)); board->board[0][6]->type = KNIGHT; board->board[0][6]->isWhite = true;
    board->board[0][7] = malloc(sizeof(Piece)); board->board[0][7]->type = ROOK; board->board[0][7]->isWhite = true;
    
    for (int j = 0; j < SIZE; j++) {
        board->board[1][j] = malloc(sizeof(Piece)); board->board[1][j]->type = PAWN; board->board[1][j]->isWhite = true;
    }

    // Place black pieces
    board->board[7][0] = malloc(sizeof(Piece)); board->board[7][0]->type = ROOK; board->board[7][0]->isWhite = false;
    board->board[7][1] = malloc(sizeof(Piece)); board->board[7][1]->type = KNIGHT; board->board[7][1]->isWhite = false;
    board->board[7][2] = malloc(sizeof(Piece)); board->board[7][2]->type = BISHOP; board->board[7][2]->isWhite = false;
    board->board[7][3] = malloc(sizeof(Piece)); board->board[7][3]->type = QUEEN; board->board[7][3]->isWhite = false;
    board->board[7][4] = malloc(sizeof(Piece)); board->board[7][4]->type = KING; board->board[7][4]->isWhite = false;
    board->board[7][5] = malloc(sizeof(Piece)); board->board[7][5]->type = BISHOP; board->board[7][5]->isWhite = false;
    board->board[7][6] = malloc(sizeof(Piece)); board->board[7][6]->type = KNIGHT; board->board[7][6]->isWhite = false;
    board->board[7][7] = malloc(sizeof(Piece)); board->board[7][7]->type = ROOK; board->board[7][7]->isWhite = false;
    
    for (int j = 0; j < SIZE; j++) {
        board->board[6][j] = malloc(sizeof(Piece)); board->board[6][j]->type = PAWN; board->board[6][j]->isWhite = false;
    }
}

void printBoard(ChessBoard *board) {
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            if (board->board[i][j] == NULL) {
                printf(". ");
            } else {
                printf("%c ", 'P' + board->board[i][j]->type - 1);
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

bool validateMove(ChessBoard *board, int startX, int startY, int endX, int endY) {
    // Simple validation, should implement rules for each piece
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return false;
    }
    if (board->board[startX][startY] == NULL) {
        return false;
    }
    if (board->board[endX][endY] != NULL && 
        board->board[startX][startY]->isWhite == board->board[endX][endY]->isWhite) {
        return false; // Can't capture own piece
    }
    return true; // Placeholder
}

bool makeMove(ChessBoard *board, int startX, int startY, int endX, int endY) {
    if (!validateMove(board, startX, startY, endX, endY)) {
        return false;
    }
    // Move piece from start to end
    board->board[endX][endY] = board->board[startX][startY];
    board->board[startX][startY] = NULL;
    return true;
}

bool isGameOver(ChessBoard *board) {
    // Placeholder for game over condition
    return false; // Always continue playing
}