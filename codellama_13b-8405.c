//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROW 10
#define MAX_COL 10
#define MAX_SIZE (MAX_ROW * MAX_COL)

typedef struct {
    int row;
    int col;
    int value;
} Cell;

void print_matrix(Cell matrix[MAX_ROW][MAX_COL]) {
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            printf("%d ", matrix[i][j].value);
        }
        printf("\n");
    }
}

void fill_matrix(Cell matrix[MAX_ROW][MAX_COL]) {
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            matrix[i][j].row = i;
            matrix[i][j].col = j;
            matrix[i][j].value = 0;
        }
    }
}

int is_percolated(Cell matrix[MAX_ROW][MAX_COL]) {
    for (int i = 0; i < MAX_ROW; i++) {
        for (int j = 0; j < MAX_COL; j++) {
            if (matrix[i][j].value == 1) {
                if (i == 0 || i == MAX_ROW - 1) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void percolate(Cell matrix[MAX_ROW][MAX_COL]) {
    int row = rand() % MAX_ROW;
    int col = rand() % MAX_COL;
    matrix[row][col].value = 1;
    if (is_percolated(matrix)) {
        return;
    }
    percolate(matrix);
}

int main() {
    srand(time(NULL));
    Cell matrix[MAX_ROW][MAX_COL];
    fill_matrix(matrix);
    print_matrix(matrix);
    percolate(matrix);
    return 0;
}