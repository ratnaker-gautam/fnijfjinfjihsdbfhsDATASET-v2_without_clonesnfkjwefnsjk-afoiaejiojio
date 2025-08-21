//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 8

// Chess piece enums
typedef enum { NONE, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;
typedef struct {
    Piece type;
    char color; // 'B' for Black, 'W' for White
} Square;

Square board[SIZE][SIZE];

// Initialize the chess board with pieces
void initializeBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j].type = NONE;
            board[i][j].color = ' ';
        }
    }

    // Set up pawns
    for (int j = 0; j < SIZE; j++) {
        board[1][j].type = PAWN;
        board[1][j].color = 'B';
        board[6][j].type = PAWN;
        board[6][j].color = 'W';
    }

    // Set up other pieces
    const Piece backRowPieces[] = {ROOK, KNIGHT, BISHOP, QUEEN, KING, BISHOP, KNIGHT, ROOK};
    for (int j = 0; j < SIZE; j++) {
        board[0][j].type = backRowPieces[j];
        board[0][j].color = 'B';
        board[7][j].type = backRowPieces[j];
        board[7][j].color = 'W';
    }
}

// Print the current state of the chessboard
void printBoard() {
    printf("  a b c d e f g h\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            char symbol = ' ';
            switch (board[i][j].type) {
                case PAWN:   symbol = (board[i][j].color == 'W') ? 'P' : 'p'; break;
                case KNIGHT: symbol = (board[i][j].color == 'W') ? 'N' : 'n'; break;
                case BISHOP: symbol = (board[i][j].color == 'W') ? 'B' : 'b'; break;
                case ROOK:   symbol = (board[i][j].color == 'W') ? 'R' : 'r'; break;
                case QUEEN:  symbol = (board[i][j].color == 'W') ? 'Q' : 'q'; break;
                case KING:   symbol = (board[i][j].color == 'W') ? 'K' : 'k'; break;
                default:     symbol = '.'; break;
            }
            printf("%c ", symbol);
        }
        printf("%d\n", i + 1);
    }
    printf("  a b c d e f g h\n");
}

// A very simplistic random move generator for fun
void generateRandomMove() {
    int fromX = rand() % SIZE;
    int fromY = rand() % SIZE;
    int toX = rand() % SIZE;
    int toY = rand() % SIZE;

    if (board[fromX][fromY].type != NONE && (toX != fromX || toY != fromY)) {
        printf("Chess Engine says: I move from (%d, %d) to (%d, %d) - Time for an adventure!\n", fromX + 1, fromY + 1, toX + 1, toY + 1);
        board[toX][toY] = board[fromX][fromY];
        board[fromX][fromY].type = NONE;
        board[fromX][fromY].color = ' ';
    } else {
        printf("Chess Engine says: No valid move here! Gotta keep looking!\n");
        generateRandomMove();  // Try again
    }
}

// Main chess game loop
int main() {
    srand(time(NULL));
    initializeBoard();
    
    printf("Welcome to the Fun Chess Engine!\n");
    printf("Prepare yourself for some silly moves!\n");

    while (1) {
        printBoard();
        generateRandomMove();
        printf("\nPress ENTER to allow the other player to move...\n");
        getchar();  // Wait for user to press ENTER
    }

    return 0;
}