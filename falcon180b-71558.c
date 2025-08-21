//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50
#define ALIVE 1
#define DEAD 0
#define NEIGHBOR_COUNT 8

int random_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void init_board(int board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = DEAD;
        }
    }
}

void print_board(int board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (board[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_alive_neighbors(int board[MAX_ROWS][MAX_COLS], int row, int col) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int r = row + i;
            int c = col + j;
            if (r >= 0 && r < MAX_ROWS && c >= 0 && c < MAX_COLS && board[r][c] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void next_generation(int board[MAX_ROWS][MAX_COLS]) {
    int new_board[MAX_ROWS][MAX_COLS];
    init_board(new_board);

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int alive_neighbors = count_alive_neighbors(board, i, j);
            if (board[i][j] == ALIVE && (alive_neighbors < 2 || alive_neighbors > 3)) {
                new_board[i][j] = DEAD;
            } else if (board[i][j] == DEAD && alive_neighbors == 3) {
                new_board[i][j] = ALIVE;
            } else {
                new_board[i][j] = board[i][j];
            }
        }
    }

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    srand(time(NULL));

    int board[MAX_ROWS][MAX_COLS];
    init_board(board);

    int start_row = random_int(0, MAX_ROWS - 1);
    int start_col = random_int(0, MAX_COLS - 1);
    board[start_row][start_col] = ALIVE;

    int num_generations = 0;
    while (num_generations < 100) {
        print_board(board);
        next_generation(board);
        num_generations++;
        usleep(100000);
    }

    return 0;
}