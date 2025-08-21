//Code Llama-13B DATASET v1.0 Category: Table Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 6
#define MAX_COLS 7

typedef struct {
    int row;
    int col;
    int value;
} Cell;

Cell cells[MAX_ROWS][MAX_COLS];

void init_cells() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            cells[i][j].row = i;
            cells[i][j].col = j;
            cells[i][j].value = 0;
        }
    }
}

void print_cells() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%d ", cells[i][j].value);
        }
        printf("\n");
    }
}

void set_random_values() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            cells[i][j].value = rand() % 10;
        }
    }
}

void set_matching_values() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (cells[i][j].value == 0) {
                cells[i][j].value = rand() % 10;
            }
        }
    }
}

void set_matching_values_reverse() {
    for (int i = MAX_ROWS - 1; i >= 0; i--) {
        for (int j = MAX_COLS - 1; j >= 0; j--) {
            if (cells[i][j].value == 0) {
                cells[i][j].value = rand() % 10;
            }
        }
    }
}

void set_alternating_values() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (cells[i][j].value == 0) {
                cells[i][j].value = (i + j) % 2;
            }
        }
    }
}

void set_alternating_values_reverse() {
    for (int i = MAX_ROWS - 1; i >= 0; i--) {
        for (int j = MAX_COLS - 1; j >= 0; j--) {
            if (cells[i][j].value == 0) {
                cells[i][j].value = (i + j) % 2;
            }
        }
    }
}

void set_diagonal_values() {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            if (cells[i][j].value == 0) {
                cells[i][j].value = abs(i - j);
            }
        }
    }
}

void set_diagonal_values_reverse() {
    for (int i = MAX_ROWS - 1; i >= 0; i--) {
        for (int j = MAX_COLS - 1; j >= 0; j--) {
            if (cells[i][j].value == 0) {
                cells[i][j].value = abs(i - j);
            }
        }
    }
}

int main() {
    srand(time(NULL));

    init_cells();

    set_random_values();
    print_cells();

    set_matching_values();
    print_cells();

    set_matching_values_reverse();
    print_cells();

    set_alternating_values();
    print_cells();

    set_alternating_values_reverse();
    print_cells();

    set_diagonal_values();
    print_cells();

    set_diagonal_values_reverse();
    print_cells();

    return 0;
}