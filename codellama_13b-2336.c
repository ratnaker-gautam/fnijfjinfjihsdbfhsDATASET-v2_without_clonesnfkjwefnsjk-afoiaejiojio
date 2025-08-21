//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_RAND 10

void print_table(int table[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", table[i][j]);
        }
        printf("\n");
    }
}

void fill_table(int table[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            table[i][j] = rand() % MAX_RAND;
        }
    }
}

void swap_rows(int table[ROWS][COLS], int row1, int row2) {
    int temp[COLS];
    for (int i = 0; i < COLS; i++) {
        temp[i] = table[row1][i];
        table[row1][i] = table[row2][i];
        table[row2][i] = temp[i];
    }
}

void sort_table(int table[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            for (int k = j + 1; k < COLS; k++) {
                if (table[i][j] > table[i][k]) {
                    swap_rows(table, j, k);
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));

    int table[ROWS][COLS];
    fill_table(table);
    print_table(table);

    sort_table(table);
    print_table(table);

    return 0;
}