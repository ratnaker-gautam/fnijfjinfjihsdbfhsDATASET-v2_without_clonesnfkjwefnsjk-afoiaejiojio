//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

// Define the Checkers board structure
typedef struct {
    int width;
    int height;
    int pieces[8][8];
} CheckersBoard;

// Initialize the Checkers board with all pieces off the board
void initializeBoard(CheckersBoard *board) {
    board->width = 8;
    board->height = 8;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board->pieces[i][j] = 0;
        }
    }
}

// Check if a piece can move to a given position on the board
int canMove(CheckersBoard *board, int x, int y, int direction) {
    if (x < 0 || y < 0 || x >= board->width || y >= board->height) {
        return 0; // Out of bounds
    }
    if (board->pieces[x][y] == 0) {
        return 0; // Empty position
    }
    if (direction == 0) { // Diagonal left
        return board->pieces[x][y] == -board->pieces[x][y - 1] && board->pieces[x][y - 1] == -board->pieces[x][y - 2];
    } else { // Diagonal right
        return board->pieces[x][y] == -board->pieces[x][y + 1] && board->pieces[x][y + 1] == -board->pieces[x][y + 2];
    }
}

// Move a piece to a given position on the board
void movePiece(CheckersBoard *board, int x, int y, int direction) {
    if (!canMove(board, x, y, direction)) {
        printf("Cannot move the piece to position (%d, %d) in direction %d\n", x, y, direction);
        return;
    }
    board->pieces[x][y] = -board->pieces[x][y - 1];
    board->pieces[x][y - 1] = 0;
    if (direction == 0) { // Diagonal left
        board->pieces[x][y] = -board->pieces[x][y + 1];
        board->pieces[x][y + 1] = 0;
    } else { // Diagonal right
        board->pieces[x][y] = -board->pieces[x][y - 1];
        board->pieces[x][y - 1] = 0;
    }
}

// Print the current state of the Checkers board
void printBoard(CheckersBoard *board) {
    for (int i = 0; i < board->width; i++) {
        for (int j = 0; j < board->height; j++) {
            if (board->pieces[i][j] == 0) {
                printf(" ");
            } else if (board->pieces[i][j] == -1) {
                printf("- ");
            } else if (board->pieces[i][j] == 1) {
                printf("X ");
            } else {
                printf("O ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the Checkers board
    CheckersBoard board;
    initializeBoard(&board);

    // Print the initial state of the board
    printf("Initial state of the board:\n");
    printBoard(&board);

    // Simulate a move by moving a piece diagonally left
    movePiece(&board, 2, 3, 0);

    // Print the updated state of the board
    printf("Updated state of the board:\n");
    printBoard(&board);

    return 0;
}