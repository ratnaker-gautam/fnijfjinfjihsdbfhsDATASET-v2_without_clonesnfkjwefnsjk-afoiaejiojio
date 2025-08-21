//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_WIDTH 100
#define BOARD_HEIGHT 50
#define CELL_SIZE 5

enum {
    EMPTY = 0,
    ALIVE = 1
};

void init_board(int board[BOARD_HEIGHT][BOARD_WIDTH]) {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = EMPTY;
        }
    }
}

void draw_board(int board[BOARD_HEIGHT][BOARD_WIDTH], int alive_cells) {
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (board[i][j] == ALIVE) {
                printf("\x1b[1;31m"); // red color
                printf("*");
                printf("\x1b[0m"); // reset color
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
    printf("\n");
    printf("Alive cells: %d\n", alive_cells);
}

void next_generation(int board[BOARD_HEIGHT][BOARD_WIDTH]) {
    int alive_cells = 0;
    int new_board[BOARD_HEIGHT][BOARD_WIDTH];
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            int alive_neighbors = 0;
            if (i > 0) {
                alive_neighbors += board[i-1][j];
            }
            if (i < BOARD_HEIGHT - 1) {
                alive_neighbors += board[i+1][j];
            }
            if (j > 0) {
                alive_neighbors += board[i][j-1];
            }
            if (j < BOARD_WIDTH - 1) {
                alive_neighbors += board[i][j+1];
            }
            if (alive_neighbors == 3) {
                new_board[i][j] = ALIVE;
                alive_cells++;
            } else if (alive_neighbors > 0 && board[i][j] == ALIVE) {
                new_board[i][j] = ALIVE;
            } else {
                new_board[i][j] = EMPTY;
            }
        }
    }
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));
    int board[BOARD_HEIGHT][BOARD_WIDTH];
    init_board(board);
    int alive_cells = 0;
    for (int i = 0; i < BOARD_HEIGHT; i++) {
        for (int j = 0; j < BOARD_WIDTH; j++) {
            if (rand() % 2 == 0) {
                board[i][j] = ALIVE;
                alive_cells++;
            }
        }
    }
    printf("Initial board:\n");
    draw_board(board, alive_cells);
    for (int generation = 0; generation < 10; generation++) {
        next_generation(board);
        printf("Generation %d:\n", generation + 1);
        draw_board(board, alive_cells);
    }
    return 0;
}