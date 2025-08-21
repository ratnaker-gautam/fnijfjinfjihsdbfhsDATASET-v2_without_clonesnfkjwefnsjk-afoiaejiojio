//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

Piece board[SIZE][SIZE];

void initBoard() {
    // Set up Pawns
    for (int i = 0; i < SIZE; i++) {
        board[1][i] = (Piece){PAWN, WHITE};
        board[6][i] = (Piece){PAWN, BLACK};
    }
    
    // Set up Rooks
    board[0][0] = board[0][7] = (Piece){ROOK, WHITE};
    board[7][0] = board[7][7] = (Piece){ROOK, BLACK};
    
    // Set up Knights
    board[0][1] = board[0][6] = (Piece){KNIGHT, WHITE};
    board[7][1] = board[7][6] = (Piece){KNIGHT, BLACK};
    
    // Set up Bishops
    board[0][2] = board[0][5] = (Piece){BISHOP, WHITE};
    board[7][2] = board[7][5] = (Piece){BISHOP, BLACK};
    
    // Set up Queens and Kings
    board[0][3] = (Piece){QUEEN, WHITE};
    board[0][4] = (Piece){KING, WHITE};
    board[7][3] = (Piece){QUEEN, BLACK};
    board[7][4] = (Piece){KING, BLACK};

    // Set empty squares
    for (int r = 2; r < 6; r++)
        for (int c = 0; c < SIZE; c++)
            board[r][c] = (Piece){EMPTY, WHITE}; // using WHITE enum just as a placeholder
}

void printBoard() {
    char symbols[] = {' ', 'P', 'R', 'N', 'B', 'Q', 'K'};
    for (int r = SIZE - 1; r >= 0; r--) {
        printf("%d ", r + 1);
        for (int c = 0; c < SIZE; c++) {
            Piece piece = board[r][c];
            if (piece.type != EMPTY) {
                char symbol = (piece.color == WHITE) ? symbols[piece.type] : tolower(symbols[piece.type]);
                printf("%c ", symbol);
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}

int isValidMove(int startX, int startY, int endX, int endY) {
    // Simple validation (implement more later)
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return 0; // Invalid move out of bounds
    }
    Piece startPiece = board[startX][startY];
    Piece endPiece = board[endX][endY];
    if (startPiece.type == EMPTY) return 0; // No piece to move
    if (startPiece.color == endPiece.color) return 0; // Cannot capture own piece

    // Placeholder for more complex rules.

    return 1; // Move is valid
}

void makeMove(int startX, int startY, int endX, int endY) {
    if (isValidMove(startX, startY, endX, endY)) {
        board[endX][endY] = board[startX][startY];
        board[startX][startY] = (Piece){EMPTY, WHITE};
    } else {
        printf("Invalid move!\n");
    }
}

int main() {
    initBoard();
    printBoard();

    char start[3], end[3];
    while (1) {
        printf("Enter your move (e.g. e2 e4) or type 'exit' to quit: ");
        scanf("%s", start);
        if (start[0] == 'e' && start[1] == 'x' && start[2] == 'i' && start[3] == 't') break;

        scanf("%s", end);
        int startX = start[1] - '1';
        int startY = start[0] - 'a';
        int endX = end[1] - '1';
        int endY = end[0] - 'a';
        
        makeMove(startX, startY, endX, endY);
        printBoard();
    }
    return 0;
}