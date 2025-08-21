//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20
#define SLEEP_TIME 100000

void print_pattern(int rows, int cols) {
    int i, j;
    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    int rows = ROWS, cols = COLS;
    while (rows > 0 && cols > 0) {
        int pattern_type = rand() % 4;
        switch (pattern_type) {
            case 0:
                rows--;
                cols -= 2;
                printf("Pattern 1:\n");
                print_pattern(rows, cols);
                break;
            case 1:
                rows--;
                cols++;
                printf("Pattern 2:\n");
                print_pattern(rows, cols);
                break;
            case 2:
                rows++;
                cols -= 2;
                printf("Pattern 3:\n");
                print_pattern(rows, cols);
                break;
            case 3:
                rows++;
                cols++;
                printf("Pattern 4:\n");
                print_pattern(rows, cols);
                break;
        }
        printf("\nPress enter to continue...\n");
        getchar();
    }

    return 0;
}