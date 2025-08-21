//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING
} PieceType;

typedef struct {
    PieceType type;
    int color; // 0 for white, 1 for black
} Piece;

typedef struct {
    Piece *board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeChessBoard(ChessBoard *chessBoard) {
    // Rest of the pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[1][i] = malloc(sizeof(Piece));
        chessBoard->board[1][i]->type = PAWN;
        chessBoard->board[1][i]->color = 1; // Black pawns

        chessBoard->board[6][i] = malloc(sizeof(Piece));
        chessBoard->board[6][i]->type = PAWN;
        chessBoard->board[6][i]->color = 0; // White pawns
    }

    // Rest of the pieces
    PieceType pieces[] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    for (int i = 0; i < BOARD_SIZE; i++) {
        // Black pieces
        chessBoard->board[0][i] = malloc(sizeof(Piece));
        chessBoard->board[0][i]->type = pieces[i];
        chessBoard->board[0][i]->color = 1; // Black

        // White pieces
        chessBoard->board[7][i] = malloc(sizeof(Piece));
        chessBoard->board[7][i]->type = pieces[i];
        chessBoard->board[7][i]->color = 0; // White 
    }

    // Empty squares
    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessBoard->board[i][j] = NULL;
        }
    }
}

void printChessBoard(ChessBoard *chessBoard) {
    for (int i = BOARD_SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chessBoard->board[i][j] == NULL) {
                printf(". ");
            } else {
                char pieceChar = '.';
                switch (chessBoard->board[i][j]->type) {
                    case PAWN: pieceChar = 'P'; break;
                    case KNIGHT: pieceChar = 'N'; break;
                    case BISHOP: pieceChar = 'B'; break;
                    case ROOK: pieceChar = 'R'; break;
                    case QUEEN: pieceChar = 'Q'; break;
                    case KING: pieceChar = 'K'; break;
                    default: break;
                }
                printf("%c%s ", pieceChar, chessBoard->board[i][j]->color == 0 ? "W" : "B");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int isMoveValid(int startX, int startY, int endX, int endY, ChessBoard *chessBoard) {
    // Basic validation for this example: check if the end position is empty or occupied by an opponent's piece
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }
    if (chessBoard->board[endX][endY] == NULL || 
        chessBoard->board[endX][endY]->color != chessBoard->board[startX][startY]->color) {
        return 1;
    }
    return 0;
}

void makeRandomMove(ChessBoard *chessBoard, int playerColor) {
    int startX, startY, endX, endY;
    while (1) {
        startX = rand() % BOARD_SIZE;
        startY = rand() % BOARD_SIZE;
        if (chessBoard->board[startX][startY] && 
            chessBoard->board[startX][startY]->color == playerColor) {
            endX = rand() % BOARD_SIZE;
            endY = rand() % BOARD_SIZE;
            if (isMoveValid(startX, startY, endX, endY, chessBoard)) {
                chessBoard->board[endX][endY] = chessBoard->board[startX][startY];
                chessBoard->board[startX][startY] = NULL;
                break; // Move made
            }
        }
    }
}

int main() {
    srand(time(NULL));

    ChessBoard chessBoard;
    initializeChessBoard(&chessBoard);
    
    int playerTurn = 0; // 0 = White, 1 = Black

    while (1) {
        printChessBoard(&chessBoard);

        if (playerTurn == 0) {
            printf("White's turn:\n");
            makeRandomMove(&chessBoard, 0);
        } else {
            printf("Black's turn:\n");
            makeRandomMove(&chessBoard, 1);
        }

        playerTurn = 1 - playerTurn; // Switch turns
    }

    // Free memory (would normally add cleanup code here)
    return 0;
}