//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define ROWS 10
#define COLS 10

void print_board(int board[ROWS][COLS]);
void game_of_life(int board[ROWS][COLS]);
void fill_board(int board[ROWS][COLS]);
void initialize_board(int board[ROWS][COLS]);

int main() {
    int board[ROWS][COLS];
    initialize_board(board);
    game_of_life(board);
    print_board(board);
    return 0;
}

void initialize_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = (i == j)? 1 : 0;
        }
    }
}

void game_of_life(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int live_neighbors = 0;
            for (int k = 0; k < 8; k++) {
                if (i - 1 >= 0 && i - 1 < ROWS && j - 1 >= 0 && j - 1 < COLS &&
                    board[i - 1][j - 1] == 1) {
                    live_neighbors++;
                }
                if (i - 1 >= 0 && i - 1 < ROWS && j + 1 < COLS &&
                    board[i - 1][j + 1] == 1) {
                    live_neighbors++;
                }
                if (i + 1 < ROWS && i + 1 >= 0 && j - 1 >= 0 && j - 1 < COLS &&
                    board[i + 1][j - 1] == 1) {
                    live_neighbors++;
                }
                if (i + 1 < ROWS && i + 1 >= 0 && j + 1 < COLS &&
                    board[i + 1][j + 1] == 1) {
                    live_neighbors++;
                }
                if (i - 1 >= 0 && i - 1 < ROWS && j == 0 && board[i - 1][j] == 1) {
                    live_neighbors++;
                }
                if (i - 1 >= 0 && i - 1 < ROWS && j == COLS - 1 && board[i - 1][j] == 1) {
                    live_neighbors++;
                }
                if (i + 1 < ROWS && i + 1 >= 0 && j == 0 && board[i + 1][j] == 1) {
                    live_neighbors++;
                }
                if (i + 1 < ROWS && i + 1 >= 0 && j == COLS - 1 && board[i + 1][j] == 1) {
                    live_neighbors++;
                }
            }
            if (board[i][j] == 1 && live_neighbors == 2 ||
                board[i][j] == 0 && live_neighbors == 3) {
                board[i][j] = 1;
            } else {
                board[i][j] = 0;
            }
        }
    }
}

void print_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void fill_board(int board[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2 + 1;
        }
    }
}