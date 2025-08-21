//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard);
void displayBoard(const ChessBoard *chessBoard);
int movePiece(ChessBoard *chessBoard, const char *move);
int isValidMove(const char *move);
void freeResources();

int main() {
    ChessBoard chessBoard;
    char move[5];

    initializeBoard(&chessBoard);
    
    while (1) {
        displayBoard(&chessBoard);
        printf("Enter your move (e.g., e2 e4) or 'quit' to exit: ");
        fgets(move, sizeof(move), stdin);

        if (strcmp(move, "quit\n") == 0) {
            break;
        }
        
        if (movePiece(&chessBoard, move)) {
            printf("Move executed: %s\n", move);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    freeResources();
    return 0;
}

void initializeBoard(ChessBoard *chessBoard) {
    const char *initialSetup[8] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strncpy(chessBoard->board[i], initialSetup[i], BOARD_SIZE);
    }
}

void displayBoard(const ChessBoard *chessBoard) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
}

int movePiece(ChessBoard *chessBoard, const char *move) {
    char from[3], to[3];
    int fromX, fromY, toX, toY;

    if (sscanf(move, "%2s %2s", from, to) != 2 || !isValidMove(move)) {
        return 0; // Invalid move
    }

    fromX = BOARD_SIZE - (from[1] - '0');
    fromY = from[0] - 'a';
    toX = BOARD_SIZE - (to[1] - '0');
    toY = to[0] - 'a';

    // If destination is empty or valid capture, move the piece
    if (chessBoard->board[fromX][fromY] != '.' && 
        (chessBoard->board[toX][toY] == '.' || 
         (chessBoard->board[toX][toY] >= 'a' && chessBoard->board[toX][toY] <= 'z') != 
         (chessBoard->board[fromX][fromY] >= 'a' && chessBoard->board[fromX][fromY] <= 'z'))) {
        
        chessBoard->board[toX][toY] = chessBoard->board[fromX][fromY];
        chessBoard->board[fromX][fromY] = '.';
        return 1; // Move successful
    }

    return 0; // Move failed
}

int isValidMove(const char *move) {
    // Simple validation: check if the move is in the correct format
    return (move[0] >= 'a' && move[0] <= 'h' && 
            move[1] >= '1' && move[1] <= '8' && 
            move[3] >= 'a' && move[3] <= 'h' && 
            move[4] >= '1' && move[4] <= '8');
}

void freeResources() {
    // No dynamic memory allocation currently; this is just a placeholder.
    // In the future, any allocated resources should be freed here.
}