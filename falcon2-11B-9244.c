//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: minimalist
#include <stdio.h>

#define ROWS 20
#define COLS 30

void initBoard(int board[ROWS][COLS]) {
    // Initialize the board with random values between 0 and 1
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

void updateBoard(int board[ROWS][COLS]) {
    // Update the board based on the rules of the Game of Life
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = 0;
            int rowStart = i - 1;
            int rowEnd = i + 1;
            int colStart = j - 1;
            int colEnd = j + 1;

            if (rowStart >= 0 && rowStart < ROWS && colStart >= 0 && colStart < COLS) {
                neighbors += board[rowStart][colStart];
            }
            if (rowEnd >= 0 && rowEnd < ROWS && colEnd >= 0 && colEnd < COLS) {
                neighbors += board[rowEnd][colEnd];
            }
            if (rowStart >= 0 && rowStart < ROWS && colEnd >= 0 && colEnd < COLS) {
                neighbors += board[rowStart][colEnd];
            }
            if (rowEnd >= 0 && rowEnd < ROWS && colStart >= 0 && colStart < COLS) {
                neighbors += board[rowEnd][colStart];
            }

            if (board[i][j] == 1 && neighbors == 2 || board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            } else {
                board[i][j] = 0;
            }
        }
    }
}

void printBoard(int board[ROWS][COLS]) {
    // Print the current state of the board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int board[ROWS][COLS];

    initBoard(board);

    int numGenerations = 10;

    for (int i = 0; i < numGenerations; i++) {
        updateBoard(board);
        printBoard(board);
    }

    return 0;
}