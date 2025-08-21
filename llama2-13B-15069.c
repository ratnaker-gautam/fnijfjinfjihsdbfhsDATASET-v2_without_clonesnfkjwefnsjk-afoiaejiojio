//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ROW_COUNT 10
#define COLUMN_COUNT 10
#define TABLE_SIZE (ROW_COUNT * COLUMN_COUNT)

typedef struct {
    char value;
    int row;
    int column;
} cell_t;

cell_t cells[TABLE_SIZE];

void init_cells() {
    int i, j;

    for (i = 0; i < ROW_COUNT; i++) {
        for (j = 0; j < COLUMN_COUNT; j++) {
            cells[i * COLUMN_COUNT + j].value = (i % 2 == 0) ? 'O' : 'X';
            cells[i * COLUMN_COUNT + j].row = i;
            cells[i * COLUMN_COUNT + j].column = j;
        }
    }
}

void print_cells() {
    int i, j;

    for (i = 0; i < ROW_COUNT; i++) {
        for (j = 0; j < COLUMN_COUNT; j++) {
            printf("%c", cells[i * COLUMN_COUNT + j].value);
        }
        printf("\n");
    }
}

void make_move(int row, int column) {
    int i, j;

    for (i = 0; i < ROW_COUNT; i++) {
        for (j = 0; j < COLUMN_COUNT; j++) {
            if (i == row && j == column) {
                cells[i * COLUMN_COUNT + j].value = (cells[i * COLUMN_COUNT + j].value == 'O') ? 'X' : 'O';
                break;
            }
        }
    }
}

int check_win() {
    int i, j;

    for (i = 0; i < ROW_COUNT; i++) {
        for (j = 0; j < COLUMN_COUNT; j++) {
            if (cells[i * COLUMN_COUNT + j].value == 'X') {
                if (check_row(i) || check_column(j)) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

int check_row(int row) {
    int i, j;

    for (i = 0; i < COLUMN_COUNT; i++) {
        if (cells[row * COLUMN_COUNT + i].value == 'X') {
            return 1;
        }
    }

    return 0;
}

int check_column(int column) {
    int i, j;

    for (i = 0; i < ROW_COUNT; i++) {
        if (cells[i * COLUMN_COUNT + column].value == 'X') {
            return 1;
        }
    }

    return 0;
}

int main() {
    srand(time(NULL));

    init_cells();

    while (1) {
        int row, column;

        printf("Enter row and column (row x column): ");
        scanf("%d%d", &row, &column);

        make_move(row, column);

        if (check_win()) {
            printf("Game over! Player %c wins!\n", (cells[row * COLUMN_COUNT + column].value == 'X') ? 'X' : 'O');
            break;
        }

        print_cells();
    }

    return 0;
}