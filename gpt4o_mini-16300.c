//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } Piece;
typedef struct {
    Piece piece;
    int isWhite; // 1 for white, 0 for black
} Square;

typedef struct {
    Square board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *cb) {
    // Setting up the pawns
    for (int i = 0; i < SIZE; i++) {
        cb->board[1][i].piece = PAWN;
        cb->board[1][i].isWhite = 1; // White pawns
        cb->board[6][i].piece = PAWN;
        cb->board[6][i].isWhite = 0; // Black pawns
    }

    // Place kings and queens
    cb->board[0][3].piece = QUEEN; cb->board[0][3].isWhite = 1;
    cb->board[0][4].piece = KING;  cb->board[0][4].isWhite = 1;
    cb->board[7][3].piece = QUEEN; cb->board[7][3].isWhite = 0;
    cb->board[7][4].piece = KING;  cb->board[7][4].isWhite = 0;

    // Place rooks
    cb->board[0][0].piece = ROOK;  cb->board[0][0].isWhite = 1;
    cb->board[0][7].piece = ROOK;  cb->board[0][7].isWhite = 1;
    cb->board[7][0].piece = ROOK;  cb->board[7][0].isWhite = 0;
    cb->board[7][7].piece = ROOK;  cb->board[7][7].isWhite = 0;

    // Place knights
    cb->board[0][1].piece = KNIGHT; cb->board[0][1].isWhite = 1;
    cb->board[0][6].piece = KNIGHT; cb->board[0][6].isWhite = 1;
    cb->board[7][1].piece = KNIGHT; cb->board[7][1].isWhite = 0;
    cb->board[7][6].piece = KNIGHT; cb->board[7][6].isWhite = 0;

    // Place bishops
    cb->board[0][2].piece = BISHOP; cb->board[0][2].isWhite = 1;
    cb->board[0][5].piece = BISHOP; cb->board[0][5].isWhite = 1;
    cb->board[7][2].piece = BISHOP; cb->board[7][2].isWhite = 0;
    cb->board[7][5].piece = BISHOP; cb->board[7][5].isWhite = 0;

    // Fill the remaining squares with empty
    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < SIZE; j++) {
            cb->board[i][j].piece = EMPTY;
        }
    }
}

void displayBoard(const ChessBoard *cb) {
    printf("    a   b   c   d   e   f   g   h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d   ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            if (cb->board[i][j].piece == EMPTY) {
                printf(" . | ");
            } else {
                printf(" %c | ", cb->board[i][j].isWhite ? 'W' : 'B');
            }
        }
        printf("\n----------------------------------\n");
    }
}

void movePiece(ChessBoard *cb, int startX, int startY, int endX, int endY) {
    if (cb->board[startX][startY].piece != EMPTY && 
        (cb->board[endX][endY].piece == EMPTY || cb->board[endX][endY].isWhite != cb->board[startX][startY].isWhite)) {
        cb->board[endX][endY] = cb->board[startX][startY]; // Move the piece
        cb->board[startX][startY].piece = EMPTY; // Clear original square
    }
}

int randomMove(int player) {
    return rand() % 3; // Randomly decide to move
}

void performAIMove(ChessBoard *cb, int player) {
    // A simple AI that randomly chooses a piece to move
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (cb->board[i][j].isWhite == player && cb->board[i][j].piece != EMPTY) {
                int moveChoice = randomMove(player);
                if (moveChoice == 0) {
                    // Move forward one square
                    if (i + 1 < SIZE && cb->board[i + 1][j].piece == EMPTY) {
                        movePiece(cb, i, j, i + 1, j);
                        return;
                    }
                }
                // Additional moves can be added here
            }
        }
    }
}

int main() {
    ChessBoard cb;
    initializeBoard(&cb);
    displayBoard(&cb);

    while (1) {
        printf("The White Knight's Turn!\n");
        performAIMove(&cb, 1);
        displayBoard(&cb);
        
        printf("The Black Knight's Turn!\n");
        performAIMove(&cb, 0);
        displayBoard(&cb);
    }

    return 0;
}