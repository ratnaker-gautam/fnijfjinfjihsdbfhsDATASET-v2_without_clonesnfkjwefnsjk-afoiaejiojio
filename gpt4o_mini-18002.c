//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define ROWS 20
#define COLS 40

void initialize_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2; // Randomly populate the board with 0s and 1s
        }
    }
}

void display_board(int board[ROWS][COLS]) {
    system("clear"); // Clear the console
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 1)
                printf("■ "); // Live cell
            else
                printf("· "); // Dead cell
        }
        printf("\n");
    }
}

int count_live_neighbors(int board[ROWS][COLS], int row, int col) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue; // Skip the cell itself

            int neighbor_row = (row + i + ROWS) % ROWS;
            int neighbor_col = (col + j + COLS) % COLS;
            count += board[neighbor_row][neighbor_col];
        }
    }
    return count;
}

void update_board(int board[ROWS][COLS]) {
    int new_board[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int live_neighbors = count_live_neighbors(board, i, j);
            // Apply the rules of Life
            if (board[i][j] == 1 && (live_neighbors == 2 || live_neighbors == 3)) {
                new_board[i][j] = 1; // Cell stays alive
            } else if (board[i][j] == 0 && live_neighbors == 3) {
                new_board[i][j] = 1; // Cell becomes alive
            } else {
                new_board[i][j] = 0; // Cell dies or remains dead
            }
        }
    }

    // Copy new board to board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    int board[ROWS][COLS];
    srand(time(NULL)); // Seed the random number generator

    initialize_board(board);

    while (1) {
        display_board(board);
        update_board(board);
        usleep(200000); // Pause for 0.2 seconds
    }

    return 0;
}