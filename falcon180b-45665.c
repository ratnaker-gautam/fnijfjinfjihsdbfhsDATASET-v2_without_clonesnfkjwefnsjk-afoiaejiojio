//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 7
#define COLS 10
#define BOX_SIZE 3

void draw_table(int table[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf(" %3d ", table[i][j]);
        }
        printf("\n");
    }
}

void generate_table(int table[ROWS][COLS]) {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            table[i][j] = rand() % 100;
        }
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int table[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS - 1; i++) {
        for (j = 0; j < COLS - 1; j++) {
            if (table[i][j] > table[i][j + 1]) {
                swap(&table[i][j], &table[i][j + 1]);
            }
        }
    }
}

int main() {
    int table[ROWS][COLS];
    generate_table(table);
    bubble_sort(table);
    printf("Sorted table:\n");
    draw_table(table);
    return 0;
}