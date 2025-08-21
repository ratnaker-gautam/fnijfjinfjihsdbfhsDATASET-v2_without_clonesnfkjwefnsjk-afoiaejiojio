//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 100
#define ALIVE 1
#define DEAD 0
#define NEIGHBORS 8

// Initialize the board with random living cells
void init_board(int board[ROWS][COLS]) {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = (rand() % 2)? ALIVE : DEAD;
        }
    }
}

// Print the current state of the board
void print_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Count the number of living neighbors around a cell
int count_neighbors(int board[ROWS][COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && board[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

// Update the board based on the rules of Conway's Game of Life
void update_board(int board[ROWS][COLS]) {
    int new_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = count_neighbors(board, i, j);
            if (board[i][j] == ALIVE) {
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    new_board[i][j] = DEAD;
                } else {
                    new_board[i][j] = ALIVE;
                }
            } else {
                if (alive_neighbors == 3) {
                    new_board[i][j] = ALIVE;
                } else {
                    new_board[i][j] = DEAD;
                }
            }
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Main function to run the game
int main() {
    int board[ROWS][COLS];
    init_board(board);
    int generation = 0;
    while (1) {
        print_board(board);
        printf("Generation %d\n", generation);
        update_board(board);
        generation++;
        if (generation == 100) {
            break;
        }
    }
    return 0;
}