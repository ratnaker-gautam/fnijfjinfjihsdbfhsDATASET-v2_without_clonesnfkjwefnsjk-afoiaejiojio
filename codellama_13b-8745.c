//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLUMNS 10

typedef struct {
    int value;
    char is_empty;
} cell_t;

void print_table(cell_t table[ROWS][COLUMNS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (table[i][j].is_empty) {
                printf("   ");
            } else {
                printf("%3d", table[i][j].value);
            }
        }
        printf("\n");
    }
}

void fill_table(cell_t table[ROWS][COLUMNS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            table[i][j].value = rand() % 10 + 1;
            table[i][j].is_empty = 0;
        }
    }
}

void solve_table(cell_t table[ROWS][COLUMNS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (table[i][j].is_empty) {
                table[i][j].value = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    cell_t table[ROWS][COLUMNS];

    fill_table(table);
    print_table(table);

    solve_table(table);
    print_table(table);

    return 0;
}