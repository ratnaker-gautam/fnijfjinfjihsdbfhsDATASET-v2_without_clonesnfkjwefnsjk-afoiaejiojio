//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    Piece piece;
    Color color;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function prototypes
void initializeBoard(ChessBoard* board);
void printBoard(ChessBoard* board);
int isValidMove(ChessBoard* board, int startX, int startY, int endX, int endY);
void movePiece(ChessBoard* board, int startX, int startY, int endX, int endY);

int main() {
    ChessBoard board;
    initializeBoard(&board);
    printBoard(&board);

    // Sample move: Move White Pawn from (1, 0) to (3, 0)
    if (isValidMove(&board, 1, 0, 3, 0)) {
        movePiece(&board, 1, 0, 3, 0);
        printBoard(&board);
    } else {
        printf("Invalid Move!\n");
    }

    return 0;
}

void initializeBoard(ChessBoard* board) {
    // Initialize all squares to empty
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->board[i][j].piece = EMPTY;
        }
    }

    // Placing White pieces
    board->board[0][0] = (Square){ROOK, WHITE};
    board->board[0][1] = (Square){KNIGHT, WHITE};
    board->board[0][2] = (Square){BISHOP, WHITE};
    board->board[0][3] = (Square){QUEEN, WHITE};
    board->board[0][4] = (Square){KING, WHITE};
    board->board[0][5] = (Square){BISHOP, WHITE};
    board->board[0][6] = (Square){KNIGHT, WHITE};
    board->board[0][7] = (Square){ROOK, WHITE};

    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[1][i] = (Square){PAWN, WHITE};
    }

    // Placing Black pieces
    board->board[7][0] = (Square){ROOK, BLACK};
    board->board[7][1] = (Square){KNIGHT, BLACK};
    board->board[7][2] = (Square){BISHOP, BLACK};
    board->board[7][3] = (Square){QUEEN, BLACK};
    board->board[7][4] = (Square){KING, BLACK};
    board->board[7][5] = (Square){BISHOP, BLACK};
    board->board[7][6] = (Square){KNIGHT, BLACK};
    board->board[7][7] = (Square){ROOK, BLACK};

    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[6][i] = (Square){PAWN, BLACK};
    }
}

void printBoard(ChessBoard* board) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece currentPiece = board->board[i][j].piece;
            char pieceChar;

            if (currentPiece == EMPTY) {
                pieceChar = '.';
            } else {
                switch (currentPiece) {
                    case PAWN:   pieceChar = 'P'; break;
                    case KNIGHT: pieceChar = 'N'; break;
                    case BISHOP: pieceChar = 'B'; break;
                    case ROOK:   pieceChar = 'R'; break;
                    case QUEEN:  pieceChar = 'Q'; break;
                    case KING:   pieceChar = 'K'; break;
                    default:     pieceChar = '?'; break;
                }
                
                if (board->board[i][j].color == BLACK) {
                    pieceChar += 32;  // Convert to lowercase
                }
            }
            printf("%c ", pieceChar);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(ChessBoard* board, int startX, int startY, int endX, int endY) {
    // Basic validation
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0; // Out of bounds
    }
    
    Square startSquare = board->board[startX][startY];
    Square endSquare = board->board[endX][endY];

    // Check if moving piece is not empty and the end square is either empty or contains an enemy piece
    return startSquare.piece != EMPTY && (endSquare.piece == EMPTY || endSquare.color != startSquare.color);
}

void movePiece(ChessBoard* board, int startX, int startY, int endX, int endY) {
    board->board[endX][endY] = board->board[startX][startY]; // Move the piece
    board->board[startX][startY] = (Square){EMPTY, WHITE};   // Empty the starting square
}