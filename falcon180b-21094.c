//Falcon-180B DATASET v1.0 Category: Table Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 10
#define MAX_COLS 10
#define MIN_VALUE 1
#define MAX_VALUE 100

int generateRandomTable(int table[MAX_ROWS][MAX_COLS]) {
    int row, col;
    srand(time(NULL));
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            table[row][col] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        }
    }
    return 0;
}

int printTable(int table[MAX_ROWS][MAX_COLS]) {
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            printf("%d ", table[row][col]);
        }
        printf("\n");
    }
}

int main() {
    int table[MAX_ROWS][MAX_COLS];
    generateRandomTable(table);
    printf("Random Table:\n");
    printTable(table);
    printf("\n");

    int sum = 0;
    int maxValue = table[0][0];
    int minValue = table[0][0];
    for (int row = 0; row < MAX_ROWS; row++) {
        for (int col = 0; col < MAX_COLS; col++) {
            sum += table[row][col];
            if (table[row][col] > maxValue) {
                maxValue = table[row][col];
            }
            if (table[row][col] < minValue) {
                minValue = table[row][col];
            }
        }
    }
    printf("Sum: %d\n", sum);
    printf("Max Value: %d\n", maxValue);
    printf("Min Value: %d\n", minValue);

    return 0;
}