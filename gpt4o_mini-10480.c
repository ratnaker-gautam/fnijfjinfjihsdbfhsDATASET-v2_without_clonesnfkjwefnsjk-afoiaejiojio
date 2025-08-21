//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BOARD_SIZE 8

// Definitions for the pieces
typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

// Structure for a chess square
typedef struct {
    Piece piece;
    Color color;
} Square;

// Structure for the chess board
typedef struct {
    Square squares[BOARD_SIZE][BOARD_SIZE];
} Board;

// Function to initialize the board
void initializeBoard(Board *board) {
    memset(board, 0, sizeof(Board)); // Clear the board
    
    // Populate the back rank for both players
    board->squares[0][0] = (Square){ROOK, BLACK};
    board->squares[0][1] = (Square){KNIGHT, BLACK};
    board->squares[0][2] = (Square){BISHOP, BLACK};
    board->squares[0][3] = (Square){QUEEN, BLACK};
    board->squares[0][4] = (Square){KING, BLACK};
    board->squares[0][5] = (Square){BISHOP, BLACK};
    board->squares[0][6] = (Square){KNIGHT, BLACK};
    board->squares[0][7] = (Square){ROOK, BLACK};

    // Populate the pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->squares[1][i] = (Square){PAWN, BLACK};
        board->squares[6][i] = (Square){PAWN, WHITE};
    }

    // Populate the back rank for white
    board->squares[7][0] = (Square){ROOK, WHITE};
    board->squares[7][1] = (Square){KNIGHT, WHITE};
    board->squares[7][2] = (Square){BISHOP, WHITE};
    board->squares[7][3] = (Square){QUEEN, WHITE};
    board->squares[7][4] = (Square){KING, WHITE};
    board->squares[7][5] = (Square){BISHOP, WHITE};
    board->squares[7][6] = (Square){KNIGHT, WHITE};
    board->squares[7][7] = (Square){ROOK, WHITE};
}

// Function to display the board
void displayBoard(const Board *board) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char pieceChar = ' ';
            switch (board->squares[i][j].piece) {
                case PAWN:   pieceChar = 'P'; break;
                case ROOK:   pieceChar = 'R'; break;
                case KNIGHT: pieceChar = 'N'; break;
                case BISHOP: pieceChar = 'B'; break;
                case QUEEN:  pieceChar = 'Q'; break;
                case KING:   pieceChar = 'K'; break;
                default:     pieceChar = '.'; break;
            }
            if (board->squares[i][j].color == WHITE) {
                pieceChar = pieceChar + ('a' - 'A'); // lowercase for white pieces
            }
            printf("%c ", pieceChar);
        }
        printf("%d\n", i + 1);
    }
    printf(" a b c d e f g h\n");
}

// Function to move a piece
bool movePiece(Board *board, int startX, int startY, int endX, int endY) {
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return false; // Invalid move
    }
    
    Square *startSquare = &board->squares[startX][startY];
    Square *endSquare = &board->squares[endX][endY];

    if (startSquare->piece == EMPTY) {
        return false; // No piece to move
    }
    
    if (endSquare->piece != EMPTY && startSquare->color == endSquare->color) {
        return false; // Cannot capture own piece
    }
    
    // Move the piece
    *endSquare = *startSquare;
    *startSquare = (Square){EMPTY, WHITE}; // Clear start square
    return true;
}

// Main function
int main() {
    Board board;
    initializeBoard(&board);
    displayBoard(&board);

    while (true) {
        char move[5];
        printf("Enter your move (e.g., e2 e4): ");
        scanf("%s", move);

        int startX = move[1] - '1';
        int startY = move[0] - 'a';
        int endX = move[4] - '1';
        int endY = move[3] - 'a';

        if (movePiece(&board, startX, startY, endX, endY)) {
            displayBoard(&board);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    return 0;
}