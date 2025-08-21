//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUMROWS 5
#define NUMCOLS 5
#define NUMCALLS 75

typedef struct {
    int number;
    int marked;
} Cell;

typedef struct {
    Cell cells[NUMROWS][NUMCOLS];
    int numMarked;
} Board;

void printBoard(Board *board) {
    for (int i = 0; i < NUMROWS; i++) {
        for (int j = 0; j < NUMCOLS; j++) {
            printf("%2d ", board->cells[i][j].number);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the bingo board
    Board board;
    for (int i = 0; i < NUMROWS; i++) {
        for (int j = 0; j < NUMCOLS; j++) {
            // Generate a random number between 1 and 75
            board.cells[i][j].number = rand() % 75 + 1;
            // Mark the cell as unmarked
            board.cells[i][j].marked = 0;
        }
    }

    // Print the bingo board
    printBoard(&board);

    // Call the bingo numbers
    int calls[NUMCALLS];
    for (int i = 0; i < NUMCALLS; i++) {
        // Generate a random number between 1 and 75
        calls[i] = rand() % 75 + 1;
    }

    // Play the bingo game
    int winner = 0;
    for (int i = 0; i < NUMCALLS && !winner; i++) {
        // Mark the called number on the board
        for (int j = 0; j < NUMROWS; j++) {
            for (int k = 0; k < NUMCOLS; k++) {
                if (board.cells[j][k].number == calls[i]) {
                    board.cells[j][k].marked = 1;
                    board.numMarked++;
                }
            }
        }

        // Check if there is a winner
        if (board.numMarked >= NUMROWS * NUMCOLS) {
            winner = 1;
        }

        // Print the bingo board
        printBoard(&board);
    }

    if (winner) {
        printf("Bingo!\n");
    } else {
        printf("No winner.\n");
    }

    return 0;
}