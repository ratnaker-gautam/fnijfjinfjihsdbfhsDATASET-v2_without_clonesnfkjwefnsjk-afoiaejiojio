//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 100
#define BOARD_ROWS 50
#define BOARD_COLS 50

// Function to initialize the board with random cells
void init_board(int board[BOARD_ROWS][BOARD_COLS]) {
    srand(time(NULL));
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Function to print the current state of the board
void print_board(int board[BOARD_ROWS][BOARD_COLS]) {
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to count the number of live neighbors around a cell
int count_live_neighbors(int board[BOARD_ROWS][BOARD_COLS], int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < BOARD_ROWS && ny >= 0 && ny < BOARD_COLS && board[nx][ny] == 1) {
                count++;
            }
        }
    }
    return count;
}

// Function to update the board based on the current state of the cells
void update_board(int board[BOARD_ROWS][BOARD_COLS]) {
    int new_board[BOARD_ROWS][BOARD_COLS];
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            int live_neighbors = count_live_neighbors(board, i, j);
            if (board[i][j] == 1 && live_neighbors < 2) {
                new_board[i][j] = 0;
            } else if (board[i][j] == 0 && live_neighbors == 3) {
                new_board[i][j] = 1;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Function to run the Game of Life simulation for a given number of generations
void game_of_life(int board[BOARD_ROWS][BOARD_COLS], int generations) {
    for (int i = 0; i < generations; i++) {
        print_board(board);
        update_board(board);
    }
}

int main() {
    int board[BOARD_ROWS][BOARD_COLS];
    init_board(board);
    game_of_life(board, 5);
    return 0;
}