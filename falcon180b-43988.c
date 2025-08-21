//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50
#define BOARD_SIZE (ROWS * COLS)

typedef struct {
    int row;
    int col;
    int age;
} Cell;

Cell board[BOARD_SIZE];

void init() {
    srand(time(NULL));

    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[i].row = rand() % ROWS;
        board[i].col = rand() % COLS;
        board[i].age = 0;
    }
}

void print_board() {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        if (board[i].age == 0) {
            printf(".");
        } else {
            printf("#");
        }
    }
    printf("\n");
}

int count_neighbors(Cell cell) {
    int count = 0;

    for (int i = -1; i <= 1; ++i) {
        for (int j = -1; j <= 1; ++j) {
            int x = cell.row + i;
            int y = cell.col + j;

            if (x >= 0 && x < ROWS && y >= 0 && y < COLS) {
                Cell neighbor = {x, y, 0};
                count += board[neighbor.row * COLS + neighbor.col].age;
            }
        }
    }

    return count;
}

void next_generation() {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        Cell cell = board[i];

        int neighbors = count_neighbors(cell);

        if (neighbors == 2 || neighbors == 3) {
            cell.age = 1;
        } else if (neighbors > 3) {
            cell.age = 0;
        } else {
            ++cell.age;
        }

        board[i] = cell;
    }
}

int main() {
    init();

    while (1) {
        print_board();
        next_generation();
        usleep(100000);
    }

    return 0;
}