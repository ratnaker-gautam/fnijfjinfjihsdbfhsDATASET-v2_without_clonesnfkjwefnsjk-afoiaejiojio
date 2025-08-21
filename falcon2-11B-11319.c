//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define ROWS 20
#define COLS 30

void print_board(int board[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%2d", board[i][j]);
        }
        printf("\n");
    }
}

void initialize_board(int board[][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = 1;
        }
    }
}

void next_generation(int board[][COLS]) {
    int next_board[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int live_neighbors = 0;
            for (int x = -1; x <= 1; x++) {
                for (int y = -1; y <= 1; y++) {
                    if (i + x >= 0 && i + x < ROWS && j + y >= 0 && j + y < COLS) {
                        if (board[i + x][j + y]) {
                            live_neighbors++;
                        }
                    }
                }
            }
            next_board[i][j] = (board[i][j] == 1 && live_neighbors < 2) || (live_neighbors == 3);
        }
    }
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

int main() {
    int board[ROWS][COLS];
    initialize_board(board);
    printf("Generation 0:\n");
    print_board(board);
    for (int i = 0; i < 10; i++) {
        next_generation(board);
        printf("Generation %d:\n", i+1);
        print_board(board);
    }
    return 0;
}