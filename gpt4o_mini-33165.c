//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY '.'

// Define piece representation
typedef enum {
    PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING, NONE
} PieceType;

// Define piece colors
typedef enum {
    WHITE, BLACK
} PieceColor;

// Define a Chess Piece structure
typedef struct {
    PieceType type;
    PieceColor color;
} Piece;

// Define a Chess Board structure
typedef struct {
    Piece board[SIZE][SIZE];
} ChessBoard;

// Function to initialize the chess board
void initializeBoard(ChessBoard *chessboard) {
    memset(chessboard->board, 0, sizeof(chessboard->board));
    
    // Initialize pawns
    for (int i = 0; i < SIZE; i++) {
        chessboard->board[1][i] = (Piece){PAWN, WHITE};
        chessboard->board[6][i] = (Piece){PAWN, BLACK};
    }

    // Initialize rooks
    chessboard->board[0][0] = chessboard->board[0][7] = (Piece){ROOK, WHITE};
    chessboard->board[7][0] = chessboard->board[7][7] = (Piece){ROOK, BLACK};

    // Initialize knights
    chessboard->board[0][1] = chessboard->board[0][6] = (Piece){KNIGHT, WHITE};
    chessboard->board[7][1] = chessboard->board[7][6] = (Piece){KNIGHT, BLACK};

    // Initialize bishops
    chessboard->board[0][2] = chessboard->board[0][5] = (Piece){BISHOP, WHITE};
    chessboard->board[7][2] = chessboard->board[7][5] = (Piece){BISHOP, BLACK};

    // Initialize queens and kings
    chessboard->board[0][3] = (Piece){QUEEN, WHITE};
    chessboard->board[0][4] = (Piece){KING, WHITE};
    chessboard->board[7][3] = (Piece){QUEEN, BLACK};
    chessboard->board[7][4] = (Piece){KING, BLACK};
}

// Function to display the chess board
void displayBoard(ChessBoard *chessboard) {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            if (chessboard->board[i][j].type == NONE) {
                printf("%c ", EMPTY);
            } else {
                char pieceSymbol = ' ';
                switch (chessboard->board[i][j].type) {
                    case PAWN:   pieceSymbol = 'P'; break;
                    case KNIGHT: pieceSymbol = 'N'; break;
                    case BISHOP: pieceSymbol = 'B'; break;
                    case ROOK:   pieceSymbol = 'R'; break;
                    case QUEEN:  pieceSymbol = 'Q'; break;
                    case KING:   pieceSymbol = 'K'; break;
                    default: break;
                }
                if (chessboard->board[i][j].color == BLACK) {
                    pieceSymbol = tolower(pieceSymbol);
                }
                printf("%c ", pieceSymbol);
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Simple evaluation function (basic piece count)
int evaluateBoard(ChessBoard *chessboard) {
    int whiteScore = 0;
    int blackScore = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (chessboard->board[i][j].color == WHITE) {
                whiteScore += (chessboard->board[i][j].type + 1); // 1 for PAWN, 2 for KNIGHT, etc.
            } else if (chessboard->board[i][j].color == BLACK) {
                blackScore += (chessboard->board[i][j].type + 1);
            }
        }
    }

    return whiteScore - blackScore; // Positive value favors white, negative favors black
}

// Main function
int main() {
    ChessBoard chessboard;
    initializeBoard(&chessboard);
    displayBoard(&chessboard);
    
    int score = evaluateBoard(&chessboard);
    printf("Board Evaluation: %d\n", score);

    return 0;
}