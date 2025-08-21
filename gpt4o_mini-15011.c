//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PAWN 'P'
#define ROOK 'R'
#define KNIGHT 'K'
#define BISHOP 'B'
#define QUEEN 'Q'
#define KING 'G'

// Declare the chess board
char chessboard[BOARD_SIZE][BOARD_SIZE];

// Function to initialize the chess board
void initializeBoard() {
    char *initialRow1 = "RKBQGKB"; // Majestic setup for the first row (White)
    char *initialRow2 = "PPPPPPPP"; // Pawns

    // Setup for the white pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessboard[0][i] = initialRow1[i];
        chessboard[1][i] = initialRow2[i];
    }

    // Setup for the black pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessboard[6][i] = initialRow2[i]; // Pawns
        chessboard[7][i] = initialRow1[i]; // Majestic setup for the black row
    }

    // Empty squares
    for (int i = 2; i < 6; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            chessboard[i][j] = EMPTY;
        }
    }
}

// Function to display the chess board
void displayBoard() {
    printf("\n  A B C D E F G H\n");
    printf(" +----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d| ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessboard[i][j]);
        }
        printf("\n");
    }
    printf(" +----------------\n");
}

// Function for simple AI move (randomly selects a valid move)
void aiMove() {
    int fromRow, fromCol, toRow, toCol;
    while (1) {
        fromRow = rand() % BOARD_SIZE;
        fromCol = rand() % BOARD_SIZE;
        toRow = rand() % BOARD_SIZE;
        toCol = rand() % BOARD_SIZE;

        if (chessboard[fromRow][fromCol] != EMPTY && 
            (toRow != fromRow || toCol != fromCol) && // Not moving to the same place
            (toRow >= 0 && toRow < BOARD_SIZE && toCol >= 0 && toCol < BOARD_SIZE)) { // Valid move
            chessboard[toRow][toCol] = chessboard[fromRow][fromCol];
            chessboard[fromRow][fromCol] = EMPTY;
            break;
        }
    }
}

// Function to convert column letter to index
int columnToIndex(char col) {
    return col - 'A';
}

// Function to convert row number to index
int rowToIndex(int row) {
    return BOARD_SIZE - row;
}

// Function to process play command
void playMove(char *move) {
    if (strlen(move) != 5) {
        printf("Invalid move format. Use format like e2e4.\n");
        return;
    }

    int fromRow = rowToIndex(move[1] - '0');
    int fromCol = columnToIndex(move[0]);
    int toRow = rowToIndex(move[3] - '0');
    int toCol = columnToIndex(move[2]);

    if (fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE ||
        chessboard[fromRow][fromCol] == EMPTY) {
        printf("Move is out of bounds or starting square is empty.\n");
        return;
    }

    // Move piece
    chessboard[toRow][toCol] = chessboard[fromRow][fromCol];
    chessboard[fromRow][fromCol] = EMPTY;
}

int main() {
    srand(time(NULL));
    initializeBoard();
    displayBoard();

    char move[6];
    while (1) {
        printf("Enter your move (like e2e4): ");
        scanf("%5s", move);
        playMove(move);
        displayBoard();
        aiMove();
        displayBoard();
    }

    return 0;
}