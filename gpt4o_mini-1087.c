//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;

typedef struct {
    PieceType type;
    bool isWhite;
} Piece;

typedef struct {
    Piece *board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->board[i][j] = NULL;
        }
    }

    // Initialize pawns
    for (int j = 0; j < SIZE; j++) {
        board->board[1][j] = malloc(sizeof(Piece));
        board->board[1][j]->type = PAWN;
        board->board[1][j]->isWhite = true;
        board->board[6][j] = malloc(sizeof(Piece));
        board->board[6][j]->type = PAWN;
        board->board[6][j]->isWhite = false;
    }

    // Initialize other pieces
    PieceType pieces[] = { ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK };

    for (int j = 0; j < SIZE; j++) {
        board->board[0][j] = malloc(sizeof(Piece));
        board->board[0][j]->type = pieces[j];
        board->board[0][j]->isWhite = true;
        board->board[7][j] = malloc(sizeof(Piece));
        board->board[7][j]->type = pieces[j];
        board->board[7][j]->isWhite = false;
    }
}

void freeBoard(ChessBoard *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            free(board->board[i][j]);
        }
    }
}

void printBoard(ChessBoard *board) {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            if (board->board[i][j] == NULL) {
                printf(". ");
            } else {
                char pieceChar;
                switch (board->board[i][j]->type) {
                    case PAWN: pieceChar = 'P'; break;
                    case KNIGHT: pieceChar = 'N'; break;
                    case BISHOP: pieceChar = 'B'; break;
                    case ROOK: pieceChar = 'R'; break;
                    case QUEEN: pieceChar = 'Q'; break;
                    case KING: pieceChar = 'K'; break;
                    default: pieceChar = '?';
                }
                printf("%c%c ", board->board[i][j]->isWhite ? pieceChar : tolower(pieceChar));
            }
        }
        printf("%d\n", i + 1);
    }
    printf(" a  b  c  d  e  f  g  h\n");
}

bool isMoveValid(ChessBoard *board, int startX, int startY, int endX, int endY) {
    Piece *movingPiece = board->board[startX][startY];
    if (movingPiece == NULL || (board->board[endX][endY] != NULL && board->board[endX][endY]->isWhite == movingPiece->isWhite)) {
        return false;
    }

    // Check simple move validations based on piece type (not comprehensive)
    if (movingPiece->type == PAWN) {
        int direction = movingPiece->isWhite ? 1 : -1;
        if (startX + direction == endX && startY == endY && board->board[endX][endY] == NULL) {
            return true;
        }
        if (startX + direction == endX && (startY + 1 == endY || startY - 1 == endY) && board->board[endX][endY] != NULL) {
            return true;
        }
    }
    return false;
}

void movePiece(ChessBoard *board, int startX, int startY, int endX, int endY) {
    if (isMoveValid(board, startX, startY, endX, endY)) {
        free(board->board[endX][endY]);
        board->board[endX][endY] = board->board[startX][startY];
        board->board[startX][startY] = NULL;
        printf("Moved piece successfully.\n");
    } else {
        printf("Invalid move.\n");
    }
}

int main() {
    ChessBoard board;
    initializeBoard(&board);
    printBoard(&board);

    // Example moves
    movePiece(&board, 1, 0, 3, 0); // Move white pawn
    printBoard(&board);

    movePiece(&board, 6, 0, 5, 0); // Move black pawn
    printBoard(&board);

    movePiece(&board, 3, 0, 5, 0); // Invalid move
    printBoard(&board);

    freeBoard(&board);
    return 0;
}