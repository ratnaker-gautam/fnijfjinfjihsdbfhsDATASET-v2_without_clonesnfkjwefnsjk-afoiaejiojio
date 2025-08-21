//Falcon-180B DATASET v1.0 Category: Data mining ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 100
#define NUM_COLS 10
#define MIN_VALUE 1
#define MAX_VALUE 100

int main() {
    int data[NUM_ROWS][NUM_COLS];
    int i, j;
    srand(time(NULL));

    // Initialize the data matrix with random values
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            data[i][j] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        }
    }

    // Print the data matrix
    printf("Data Matrix:\n");
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%d ", data[i][j]);
        }
        printf("\n");
    }

    // Calculate the mean and standard deviation of each column
    double mean[NUM_COLS];
    double std_dev[NUM_COLS];
    for (j = 0; j < NUM_COLS; j++) {
        double sum = 0;
        for (i = 0; i < NUM_ROWS; i++) {
            sum += data[i][j];
        }
        mean[j] = sum / NUM_ROWS;

        double squared_diffs_sum = 0;
        for (i = 0; i < NUM_ROWS; i++) {
            squared_diffs_sum += pow(data[i][j] - mean[j], 2);
        }
        std_dev[j] = sqrt(squared_diffs_sum / NUM_ROWS);
    }

    // Print the mean and standard deviation of each column
    printf("\nMean:\n");
    for (j = 0; j < NUM_COLS; j++) {
        printf("Column %d: %.2f\n", j + 1, mean[j]);
    }

    printf("\nStandard Deviation:\n");
    for (j = 0; j < NUM_COLS; j++) {
        printf("Column %d: %.2f\n", j + 1, std_dev[j]);
    }

    return 0;
}