//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: single-threaded
#include <stdio.h>

#define ROWS 7
#define COLS 10

void print_periodic_table() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

void fill_table() {
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            switch (i * COLS + j) {
                case 0:
                    printf("H");
                    break;
                case 1:
                    printf("He");
                    break;
                case 2:
                    printf("Li");
                    break;
                case 3:
                    printf("Be");
                    break;
                case 4:
                    printf("B");
                    break;
                case 5:
                    printf("C");
                    break;
                case 6:
                    printf("N");
                    break;
                case 7:
                    printf("O");
                    break;
                case 8:
                    printf("F");
                    break;
                case 9:
                    printf("Ne");
                    break;
                default:
                    printf(" ");
                    break;
            }
        }
    }
}

int main() {
    print_periodic_table();
    fill_table();

    return 0;
}