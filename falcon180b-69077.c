//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define ALIVE 1
#define DEAD 0

// Function to print the board
void print_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

// Function to initialize the board with random values
void init_board(int board[ROWS][COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to count the number of neighbors of a cell
int count_neighbors(int board[ROWS][COLS], int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < COLS) && (y + j >= 0 && y + j < ROWS)) {
                count += board[y + i][x + j];
            }
        }
    }
    return count;
}

// Function to update the board
void update_board(int board[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j] == ALIVE) {
                if (neighbors < 2) {
                    board[i][j] = DEAD;
                }
            } else {
                if (neighbors == 3) {
                    board[i][j] = ALIVE;
                }
            }
        }
    }
}

// Main function
int main() {
    int board[ROWS][COLS];
    init_board(board);
    int gen = 0;

    while (1) {
        printf("Generation %d\n", gen);
        print_board(board);
        update_board(board);
        gen++;
        if (gen == 100) {
            break;
        }
    }

    return 0;
}