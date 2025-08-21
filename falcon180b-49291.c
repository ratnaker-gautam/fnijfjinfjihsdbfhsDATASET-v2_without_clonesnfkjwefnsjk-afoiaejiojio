//Falcon-180B DATASET v1.0 Category: Data mining ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 10
#define NUM_COLS 5
#define MAX_VALUE 100

int main() {
    int data[NUM_ROWS][NUM_COLS];
    int i, j;

    // Initialize random seed
    srand(time(NULL));

    // Fill data with random values
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            data[i][j] = rand() % MAX_VALUE;
        }
    }

    // Print data
    printf("Data:\n");
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%d ", data[i][j]);
        }
        printf("\n");
    }

    // Find maximum value in each column
    int max_values[NUM_COLS];
    for (j = 0; j < NUM_COLS; j++) {
        max_values[j] = data[0][j];
        for (i = 1; i < NUM_ROWS; i++) {
            if (data[i][j] > max_values[j]) {
                max_values[j] = data[i][j];
            }
        }
    }

    // Print maximum values in each column
    printf("\nMaximum values in each column:\n");
    for (j = 0; j < NUM_COLS; j++) {
        printf("%d ", max_values[j]);
    }
    printf("\n");

    return 0;
}