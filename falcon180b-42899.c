//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 20
#define MAX_COLS 30

void print_header(int row, int col) {
    printf("+----");
    for (int i = 1; i < col; i++) {
        printf("----+");
    }
    printf("\n");
}

void print_pattern(int row, int col) {
    printf("|");
    for (int i = 1; i < col; i++) {
        printf(" ");
    }
    printf("|\n");
}

void print_footer(int row, int col) {
    printf("+----");
    for (int i = 1; i < col; i++) {
        printf("----+");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int rows = rand() % MAX_ROWS + 1;
    int cols = rand() % MAX_COLS + 1;

    printf("Row: %d, Column: %d\n", rows, cols);

    print_header(rows, cols);

    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= cols; j++) {
            int num = rand() % 10;
            printf("%d ", num);
        }
        printf("\n");
    }

    print_footer(rows, cols);

    return 0;
}