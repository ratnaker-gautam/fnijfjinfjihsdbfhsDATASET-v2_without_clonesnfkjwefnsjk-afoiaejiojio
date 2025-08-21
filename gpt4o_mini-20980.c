//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;
typedef enum { WHITE, BLACK } PlayerColor;

typedef struct {
    PieceType type;
    PlayerColor color;
} Square;

typedef struct {
    Square board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

// Function prototypes
void initializeBoard(ChessBoard *board);
void printBoard(const ChessBoard *board);
int movePiece(ChessBoard *board, int startX, int startY, int endX, int endY);
int isValidMove(const ChessBoard *board, int startX, int startY, int endX, int endY);

void initializeBoard(ChessBoard *board) {
    memset(board, 0, sizeof(ChessBoard));
    
    // Initialize white pieces
    board->board[0][0] = (Square){ ROOK, WHITE };
    board->board[0][1] = (Square){ KNIGHT, WHITE };
    board->board[0][2] = (Square){ BISHOP, WHITE };
    board->board[0][3] = (Square){ QUEEN, WHITE };
    board->board[0][4] = (Square){ KING, WHITE };
    board->board[0][5] = (Square){ BISHOP, WHITE };
    board->board[0][6] = (Square){ KNIGHT, WHITE };
    board->board[0][7] = (Square){ ROOK, WHITE };
    
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[1][i] = (Square){ PAWN, WHITE };
    }

    // Initialize black pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->board[6][i] = (Square){ PAWN, BLACK };
    }
    board->board[7][0] = (Square){ ROOK, BLACK };
    board->board[7][1] = (Square){ KNIGHT, BLACK };
    board->board[7][2] = (Square){ BISHOP, BLACK };
    board->board[7][3] = (Square){ QUEEN, BLACK };
    board->board[7][4] = (Square){ KING, BLACK };
    board->board[7][5] = (Square){ BISHOP, BLACK };
    board->board[7][6] = (Square){ KNIGHT, BLACK };
    board->board[7][7] = (Square){ ROOK, BLACK };
}

void printBoard(const ChessBoard *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Square square = board->board[i][j];
            if (square.type == EMPTY) {
                printf(". ");
            } else {
                char piece;
                switch (square.type) {
                    case PAWN: piece = 'P'; break;
                    case ROOK: piece = 'R'; break;
                    case KNIGHT: piece = 'N'; break;
                    case BISHOP: piece = 'B'; break;
                    case QUEEN: piece = 'Q'; break;
                    case KING: piece = 'K'; break;
                    default: piece = '?'; break;
                }
                printf("%c%c ", (square.color == WHITE) ? piece : piece + 32); // Lowercase for black
            }
        }
        printf("\n");
    }
}

int isValidMove(const ChessBoard *board, int startX, int startY, int endX, int endY) {
    // Basic move validation (for simplicity)
    if (startX < 0 || startX >= BOARD_SIZE || startY < 0 || startY >= BOARD_SIZE ||
        endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }
    
    Square startSquare = board->board[startX][startY];
    Square endSquare = board->board[endX][endY];

    if (startSquare.type == EMPTY || (endSquare.color == startSquare.color)) {
        return 0;
    } 
   
    // Simple pawn movement logic (without pawn promotion)
    if (startSquare.type == PAWN) {
        if ((startSquare.color == WHITE && startX == 1 && endX == 3 && startY == endY && endSquare.type == EMPTY) ||
            (startSquare.color == WHITE && endX == startX + 1 && startY == endY && endSquare.type == EMPTY) ||
            (startSquare.color == BLACK && startX == 6 && endX == 4 && startY == endY && endSquare.type == EMPTY) ||
            (startSquare.color == BLACK && endX == startX - 1 && startY == endY && endSquare.type == EMPTY) ||
            (startSquare.color == WHITE && endX == startX + 1 && abs(startY - endY) == 1 && endSquare.color == BLACK) ||
            (startSquare.color == BLACK && endX == startX - 1 && abs(startY - endY) == 1 && endSquare.color == WHITE)) {
            return 1; // Valid pawn move
        }
    }
    
    return 0; // Invalid move for now
}

int movePiece(ChessBoard *board, int startX, int startY, int endX, int endY) {
    if (isValidMove(board, startX, startY, endX, endY)) {
        board->board[endX][endY] = board->board[startX][startY];
        board->board[startX][startY] = (Square){ EMPTY, WHITE };
        return 1; // Move successful
    }
    return 0; // Move failed
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);

    printf("Welcome to Simple Chess Engine\n");

    while (1) {
        printBoard(&chessBoard);
        int startX, startY, endX, endY;

        printf("Enter your move (startX startY endX endY): ");
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (!movePiece(&chessBoard, startX, startY, endX, endY)) {
            printf("Invalid move, please try again.\n");
        }
    }
    return 0;
}