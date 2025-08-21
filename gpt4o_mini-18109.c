//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

// Define the chess pieces
typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} Piece;

// Define the colors
typedef enum {
    WHITE, BLACK
} Color;

typedef struct {
    Piece piece;
    Color color;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function prototypes
void initializeBoard(ChessBoard *chessBoard);
void printBoard(const ChessBoard *chessBoard);
int movePiece(ChessBoard *chessBoard, int startX, int startY, int endX, int endY);
void cleanup(ChessBoard *chessBoard);

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    
    printBoard(&chessBoard);

    int startX, startY, endX, endY;
    
    while (1) {
        printf("Enter move (startX startY endX endY) or -1 to exit: ");
        scanf("%d", &startX);
        
        if (startX == -1) break; // Exit on -1
        scanf("%d %d %d", &startY, &endX, &endY);

        if (movePiece(&chessBoard, startX, startY, endX, endY)) {
            printBoard(&chessBoard);
        } else {
            printf("Invalid move!\n");
        }
    }
    
    cleanup(&chessBoard);
    return 0;
}

void initializeBoard(ChessBoard *chessBoard) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessBoard->board[i][j].piece = EMPTY;
            chessBoard->board[i][j].color = WHITE;
        }
    }

    // Initialize pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[1][i].piece = PAWN;
        chessBoard->board[1][i].color = WHITE;
        chessBoard->board[6][i].piece = PAWN;
        chessBoard->board[6][i].color = BLACK;
    }

    // Initialize rooks
    chessBoard->board[0][0].piece = ROOK;
    chessBoard->board[0][0].color = WHITE;
    chessBoard->board[0][7].piece = ROOK;
    chessBoard->board[0][7].color = WHITE;
    chessBoard->board[7][0].piece = ROOK;
    chessBoard->board[7][0].color = BLACK;
    chessBoard->board[7][7].piece = ROOK;
    chessBoard->board[7][7].color = BLACK;

    // Initialize knights
    chessBoard->board[0][1].piece = KNIGHT;
    chessBoard->board[0][1].color = WHITE;
    chessBoard->board[0][6].piece = KNIGHT;
    chessBoard->board[0][6].color = WHITE;
    chessBoard->board[7][1].piece = KNIGHT;
    chessBoard->board[7][1].color = BLACK;
    chessBoard->board[7][6].piece = KNIGHT;
    chessBoard->board[7][6].color = BLACK;

    // Initialize bishops
    chessBoard->board[0][2].piece = BISHOP;
    chessBoard->board[0][2].color = WHITE;
    chessBoard->board[0][5].piece = BISHOP;
    chessBoard->board[0][5].color = WHITE;
    chessBoard->board[7][2].piece = BISHOP;
    chessBoard->board[7][2].color = BLACK;
    chessBoard->board[7][5].piece = BISHOP;
    chessBoard->board[7][5].color = BLACK;

    // Initialize queens and kings
    chessBoard->board[0][3].piece = QUEEN;
    chessBoard->board[0][3].color = WHITE;
    chessBoard->board[0][4].piece = KING;
    chessBoard->board[0][4].color = WHITE;
    chessBoard->board[7][3].piece = QUEEN;
    chessBoard->board[7][3].color = BLACK;
    chessBoard->board[7][4].piece = KING;
    chessBoard->board[7][4].color = BLACK;
}

void printBoard(const ChessBoard *chessBoard) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (chessBoard->board[i][j].piece) {
                case EMPTY: printf(". "); break;
                case PAWN: printf("P "); break;
                case KNIGHT: printf("N "); break;
                case BISHOP: printf("B "); break;
                case ROOK: printf("R "); break;
                case QUEEN: printf("Q "); break;
                case KING: printf("K "); break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

int movePiece(ChessBoard *chessBoard, int startX, int startY, int endX, int endY) {
    // Validating the move (incomplete)
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0; // Invalid move
    }
    if (chessBoard->board[startY][startX].piece == EMPTY) {
        return 0; // No piece to move
    }
    
    // Move the piece
    chessBoard->board[endY][endX] = chessBoard->board[startY][startX];
    chessBoard->board[startY][startX].piece = EMPTY; // Empty the old square
    return 1; // Move successful
}

void cleanup(ChessBoard *chessBoard) {
    // Currently, no dynamic memory allocation is used, but kept for future.
}