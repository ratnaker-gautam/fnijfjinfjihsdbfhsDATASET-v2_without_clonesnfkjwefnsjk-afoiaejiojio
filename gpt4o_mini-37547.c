//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

// Function to initialize the board
void initializeBoard(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = 'B'; // Black pieces
                } else if (i > 4) {
                    board[i][j] = 'R'; // Red pieces
                } else {
                    board[i][j] = '.'; // Empty square
                }
            } else {
                board[i][j] = ' '; // Invalid position
            }
        }
    }
}

// Function to display the board
void displayBoard(char board[SIZE][SIZE]) {
    printf("\n   A B C D E F G H\n");
    printf("  -----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c|", board[i][j]);
        }
        printf("\n  -----------------\n");
    }
}

// Function to check if a move is valid
int isValidMove(char board[SIZE][SIZE], int fromRow, int fromCol, int toRow, int toCol) {
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) return 0; // Out of bounds
    if (board[toRow][toCol] != '.') return 0; // Target square must be empty
    if (board[fromRow][fromCol] == ' ') return 0; // Must have a piece to move
    
    int direction = (board[fromRow][fromCol] == 'R') ? -1 : 1; // Direction based on piece color
    if (toRow == fromRow + direction && (toCol == fromCol - 1 || toCol == fromCol + 1)) {
        return 1; // Simple move
    }
    if (toRow == fromRow + 2 * direction && (toCol == fromCol - 2 || toCol == fromCol + 2)) {
        int jumpedRow = fromRow + direction;
        int jumpedCol = (toCol == fromCol - 2) ? fromCol - 1 : fromCol + 1;
        if (board[jumpedRow][jumpedCol] != '.' && board[jumpedRow][jumpedCol] != ' ') {
            return 1; // Jump move
        }
    }
    return 0; // Invalid move
}

// Function to perform the move
void makeMove(char board[SIZE][SIZE], int fromRow, int fromCol, int toRow, int toCol) {
    char piece = board[fromRow][fromCol];
    board[fromRow][fromCol] = '.'; // Clear the original position
    board[toRow][toCol] = piece; // Place the piece at the target position
    
    // Capture logic for jump moves
    if (abs(toRow - fromRow) == 2) {
        int jumpedRow = (fromRow + toRow) / 2;
        int jumpedCol = (fromCol + toCol) / 2;
        board[jumpedRow][jumpedCol] = '.'; // Remove the captured piece
    }
}

// Function to get user input for moves
void getMove(int *fromRow, int *fromCol, int *toRow, int *toCol) {
    char from[3], to[3];
    printf("Enter your move (e.g., A3 B4): ");
    scanf("%s %s", from, to);

    *fromCol = from[0] - 'A';
    *fromRow = from[1] - '1';
    *toCol = to[0] - 'A';
    *toRow = to[1] - '1';
}

// Main game loop
int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    displayBoard(board);

    int turn = 0; // 0 for Red, 1 for Black
    while (1) {
        int fromRow, fromCol, toRow, toCol;
        getMove(&fromRow, &fromCol, &toRow, &toCol);

        // Check for turn validity
        if ((turn == 0 && board[fromRow][fromCol] == 'R') || (turn == 1 && board[fromRow][fromCol] == 'B')) {
            if (isValidMove(board, fromRow, fromCol, toRow, toCol)) {
                makeMove(board, fromRow, fromCol, toRow, toCol);
                displayBoard(board);
                turn = 1 - turn; // Switch turns
            } else {
                printf("Invalid move. Try again.\n");
            }
        } else {
            printf("It's not your turn. Try again.\n");
        }
    }
    return 0;
}