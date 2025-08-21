//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 9

typedef struct {
    int matrix[MAX_SIZE][MAX_SIZE];
    int row_count;
    int col_count;
} sudoku;

void print_matrix(const sudoku* s) {
    int row = 0;
    int col = 0;
    printf("+-------+-------+-------+\n");
    for (int i = 0; i < s->row_count; i++) {
        for (int j = 0; j < s->col_count; j++) {
            printf("%d ", s->matrix[i][j]);
            if (j % 3 == 2) {
                printf("|");
            }
        }
        if (i % 3 == 2) {
            printf("+-------+-------+-------+\n");
        }
    }
    printf("+-------+-------+-------+\n");
}

int is_valid(const sudoku* s, int row, int col, int num) {
    int i, j;
    for (i = 0; i < s->row_count; i++) {
        for (j = 0; j < s->col_count; j++) {
            if (s->matrix[i][j] == num && i!= row && j!= col) {
                return 0;
            }
            if (s->matrix[i][j] == -1 && i == row && j == col) {
                return 0;
            }
        }
    }
    return 1;
}

void solve(sudoku* s) {
    int row, col, num;
    int i;
    for (i = 0; i < s->row_count * s->col_count; i++) {
        row = i / s->col_count;
        col = i % s->col_count;
        if (s->matrix[row][col] == -1) {
            for (num = 1; num <= 9; num++) {
                if (is_valid(s, row, col, num)) {
                    s->matrix[row][col] = num;
                    solve(s);
                    if (s->matrix[row][col] == -1) {
                        s->matrix[row][col] = -1;
                        break;
                    } else {
                        continue;
                    }
                }
            }
        }
    }
}

int main() {
    sudoku s;
    s.row_count = 9;
    s.col_count = 9;
    int i, j;
    for (i = 0; i < s.row_count; i++) {
        for (j = 0; j < s.col_count; j++) {
            s.matrix[i][j] = -1;
        }
    }
    s.matrix[2][2] = 2;
    s.matrix[3][3] = 3;
    s.matrix[4][4] = 4;
    s.matrix[5][5] = 5;
    s.matrix[6][6] = 6;
    s.matrix[7][7] = 7;
    s.matrix[8][8] = 8;
    s.matrix[0][0] = 0;
    s.matrix[0][1] = 1;
    s.matrix[0][8] = 9;
    s.matrix[1][1] = 0;
    s.matrix[1][8] = 1;
    s.matrix[2][8] = 0;
    s.matrix[8][0] = 0;
    s.matrix[8][1] = 0;
    s.matrix[8][2] = 0;
    s.matrix[8][3] = 0;
    s.matrix[8][4] = 0;
    s.matrix[8][5] = 0;
    s.matrix[8][6] = 0;
    s.matrix[8][7] = 0;
    solve(&s);
    print_matrix(&s);
    return 0;
}