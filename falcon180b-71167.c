//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define BOARD_SIZE (ROWS * COLS)
#define NEIGHBOR_COUNT 8

int board[BOARD_SIZE];

void init_board() {
    int seed = time(NULL);
    srand(seed);

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = rand() % 2;
    }
}

void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i * COLS + j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int nx = (x + i + ROWS) % ROWS;
            int ny = (y + j + COLS) % COLS;
            count += board[nx * COLS + ny];
        }
    }
    return count;
}

void next_generation() {
    int new_board[BOARD_SIZE];

    for (int i = 0; i < BOARD_SIZE; i++) {
        int n = count_neighbors(i / COLS, i % COLS);
        if (board[i] == 1 && (n < 2 || n > 3)) {
            new_board[i] = 0;
        } else if (board[i] == 0 && n == 3) {
            new_board[i] = 1;
        } else {
            new_board[i] = board[i];
        }
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        board[i] = new_board[i];
    }
}

int main() {
    init_board();
    printf("Initial Board:\n");
    print_board();

    for (int i = 0; i < 10; i++) {
        next_generation();
        printf("Generation %d:\n", i + 1);
        print_board();
        sleep(1);
    }

    return 0;
}