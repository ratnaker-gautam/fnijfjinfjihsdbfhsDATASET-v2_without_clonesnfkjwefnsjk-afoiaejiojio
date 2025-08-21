//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PAWN 'P'
#define KING 'K'
#define QUEEN 'Q'
#define KNIGHT 'N'
#define BISHOP 'B'
#define ROOK 'R'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    char *pieces = "RNBQKBNR";
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[0][i] = pieces[i]; // Black pieces
        chessBoard->board[1][i] = PAWN;       // Black pawns
        chessBoard->board[6][i] = PAWN + 32;  // White pawns (lowercase)
        chessBoard->board[7][i] = pieces[i] + 32; // White pieces (lowercase)
    }

    for (int r = 2; r < 6; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            chessBoard->board[r][c] = EMPTY;
}

void printBoard(ChessBoard *chessBoard) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(const char *move) {
    if (strlen(move) != 4)
        return 0;
    
    int startCol = move[0] - 'a';
    int startRow = 8 - (move[1] - '0');
    int endCol = move[2] - 'a';
    int endRow = 8 - (move[3] - '0');

    if (startCol < 0 || startCol >= BOARD_SIZE || startRow < 0 ||
        startRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE ||
        endRow < 0 || endRow >= BOARD_SIZE)
        return 0;

    return 1;
}

void movePiece(ChessBoard *chessBoard, const char *move) {
    int startCol = move[0] - 'a';
    int startRow = 8 - (move[1] - '0');
    int endCol = move[2] - 'a';
    int endRow = 8 - (move[3] - '0');

    chessBoard->board[endRow][endCol] = chessBoard->board[startRow][startCol];
    chessBoard->board[startRow][startCol] = EMPTY;
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    
    char move[5];
    while (1) {
        printBoard(&chessBoard);
        printf("Enter your move (e.g., e2 e4) or 'exit' to quit: ");
        fgets(move, sizeof(move), stdin);
        
        if (strncmp(move, "exit", 4) == 0)
            break;

        // Move formatting: e2e4
        char start[3] = {move[0], move[1], '\0'};
        char end[3] = {move[3], move[4], '\0'};
        char fullMove[5] = {move[0], move[1], move[3], move[4], '\0'};

        if (isValidMove(fullMove)) {
            movePiece(&chessBoard, fullMove);
        } else {
            printf("Invalid move! Please try again.\n");
        }
    }
    
    return 0;
}