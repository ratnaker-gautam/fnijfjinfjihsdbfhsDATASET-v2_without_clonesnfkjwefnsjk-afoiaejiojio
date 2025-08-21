//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

// Define a board structure with 8 rows and 8 columns
typedef struct {
    int board[8][8];
} Board;

// Define a function to print the board
void printBoard(Board *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", board->board[i][j]);
        }
        printf("\n");
    }
}

// Define a function to move a piece in the specified direction
void movePiece(Board *board, int row, int col, int dir) {
    int newRow, newCol;
    switch (dir) {
        case 0: // Up
            newRow = row - 1;
            newCol = col;
            break;
        case 1: // Right
            newRow = row;
            newCol = col + 1;
            break;
        case 2: // Down
            newRow = row + 1;
            newCol = col;
            break;
        case 3: // Left
            newRow = row;
            newCol = col - 1;
            break;
    }

    // Check if the new position is on the board and not occupied
    if (newRow >= 0 && newRow < 8 && newCol >= 0 && newCol < 8 && board->board[newRow][newCol] == 0) {
        // Check if the piece is still alive and has not reached the other side of the board
        if (board->board[row][col]!= 0 && ((newRow == 7 && dir == 0) || (newRow == 0 && dir == 1) || (newRow == 7 && dir == 2) || (newRow == 0 && dir == 3))) {
            // Update the board and print it
            board->board[newRow][newCol] = board->board[row][col];
            board->board[row][col] = 0;
            printBoard(board);
        }
    }
}

// Define a function to check if a player has won
int isWinner(Board *board, int player) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board->board[i][j]!= 0 && board->board[i][j] == player) {
                return 1;
            }
        }
    }

    // Check for a diagonal win
    for (int i = 0; i < 8; i++) {
        if (board->board[i][i]!= 0 && board->board[i][i] == player) {
            return 1;
        }
    }

    return 0;
}

// Main function
int main() {
    Board board;
    board.board[0][0] = 1; // Red piece at (0, 0)
    board.board[0][1] = 2; // Red piece at (0, 1)
    board.board[1][0] = 3; // Red piece at (1, 0)
    board.board[1][1] = 4; // Red piece at (1, 1)
    board.board[2][0] = 5; // Red piece at (2, 0)
    board.board[2][1] = 6; // Red piece at (2, 1)
    board.board[2][2] = 7; // Red piece at (2, 2)
    board.board[3][0] = 8; // Red piece at (3, 0)
    board.board[3][1] = 9; // Red piece at (3, 1)
    board.board[3][2] = 10; // Red piece at (3, 2)
    board.board[3][3] = 11; // Red piece at (3, 3)
    board.board[4][0] = 12; // Red piece at (4, 0)
    board.board[4][1] = 13; // Red piece at (4, 1)
    board.board[4][2] = 14; // Red piece at (4, 2)
    board.board[4][3] = 15; // Red piece at (4, 3)
    board.board[4][4] = 16; // Red piece at (4, 4)
    board.board[5][0] = 17; // Red piece at (5, 0)
    board.board[5][1] = 18; // Red piece at (5, 1)
    board.board[5][2] = 19; // Red piece at (5, 2)
    board.board[5][3] = 20; // Red piece at (5, 3)
    board.board[5][4] = 21; // Red piece at (5, 4)
    board.board[5][5] = 22; // Red piece at (5, 5)
    board.board[5][6] = 23; // Red piece at (5, 6)
    board.board[5][7] = 24; // Red piece at (5, 7)
    board.board[6][0] = 25; // Red piece at (6, 0)
    board.board[6][1] = 26; // Red piece at (6, 1)
    board.board[6][2] = 27; // Red piece at (6, 2)
    board.board[6][3] = 28; // Red piece at (6, 3)
    board.board[6][4] = 29; // Red piece at (6, 4)
    board.board[6][5] = 30; // Red piece at (6, 5)
    board.board[6][6] = 31; // Red piece at (6, 6)
    board.board[6][7] = 32; // Red piece at (6, 7)
    board.board[7][0] = 33; // Red piece at (7, 0)
    board.board[7][1] = 34; // Red piece at (7, 1)
    board.board[7][2] = 35; // Red piece at (7, 2)
    board.board[7][3] = 36; // Red piece at (7, 3)
    board.board[7][4] = 37; // Red piece at (7, 4)
    board.board[7][5] = 38; // Red piece at (7, 5)
    board.board[7][6] = 39; // Red piece at (7, 6)
    board.board[7][7] = 40; // Red piece at (7, 7)

    // Print the initial board
    printBoard(&board);

    while (!isWinner(&board, 1)) {
        // Print the current board
        printBoard(&board);

        // Ask the user for input
        int row, col, dir;
        printf("Enter row, col, and direction (0-3): ");
        scanf("%d %d %d", &row, &col, &dir);

        // Move the piece
        movePiece(&board, row, col, dir);
    }

    // Print the final board
    printBoard(&board);

    return 0;
}