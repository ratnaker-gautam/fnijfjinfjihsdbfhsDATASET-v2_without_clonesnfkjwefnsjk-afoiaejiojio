//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

// Define chess pieces
#define EMPTY ' '
#define PAWN 'P'
#define ROOK 'R'
#define KNIGHT 'N'
#define BISHOP 'B'
#define QUEEN 'Q'
#define KING 'K'

// Function prototypes
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]);
int isMoveValid(char board[BOARD_SIZE][BOARD_SIZE], int fromX, int fromY, int toX, int toY);
void makeRandomMove(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char chessBoard[BOARD_SIZE][BOARD_SIZE];
    initializeBoard(chessBoard);

    srand(time(NULL));  // Seed for random move generation

    while (1) {
        printBoard(chessBoard);
        makeRandomMove(chessBoard);
    }

    return 0;
}

// Function to initialize the chess board
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    // Place pieces, pawns, and empty spaces
    char initialSetup[8][8] = {
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = initialSetup[i][j];
        }
    }
}

// Function to print the chess board
void printBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    printf("\n  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n +----------------+\n");
    }
}

// Function to validate a move (for simplicity, allowing any move)
int isMoveValid(char board[BOARD_SIZE][BOARD_SIZE], int fromX, int fromY, int toX, int toY) {
    // Current implementation accepts all moves as valid
    return (fromX >= 0 && fromX < 8 && fromY >= 0 && fromY < 8 && 
            toX >= 0 && toX < 8 && toY >= 0 && toY < 8);
}

// Function for random pawn movement
void makeRandomMove(char board[BOARD_SIZE][BOARD_SIZE]) {
    int fromX, fromY, toX, toY;

    // Generate random move indexes
    do {
        fromX = rand() % BOARD_SIZE;
        fromY = rand() % BOARD_SIZE;
        toX = rand() % BOARD_SIZE;
        toY = rand() % BOARD_SIZE;
    } while (!isMoveValid(board, fromX, fromY, toX, toY) || board[fromX][fromY] == EMPTY);

    // Move the piece
    board[toX][toY] = board[fromX][fromY];
    board[fromX][fromY] = EMPTY;

    printf("Moved from [%d, %d] to [%d, %d]\n", fromX, fromY, toX, toY);
}