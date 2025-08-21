//Falcon-180B DATASET v1.0 Category: Data mining ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_ROWS 10
#define NUM_COLS 10
#define MIN_VALUE 0
#define MAX_VALUE 100

int main() {
    int i, j;
    int data[NUM_ROWS][NUM_COLS];

    // Generate random data
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            data[i][j] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        }
    }

    // Print the data
    printf("Data:\n");
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%d ", data[i][j]);
        }
        printf("\n");
    }

    // Calculate the mean
    double mean = 0.0;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            mean += data[i][j];
        }
    }
    mean /= (NUM_ROWS * NUM_COLS);
    printf("Mean: %.2f\n", mean);

    // Calculate the standard deviation
    double deviation = 0.0;
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            deviation += pow((data[i][j] - mean), 2);
        }
    }
    deviation /= (NUM_ROWS * NUM_COLS);
    deviation = sqrt(deviation);
    printf("Standard deviation: %.2f\n", deviation);

    // Calculate the correlation between two columns
    int column1 = 0;
    int column2 = 1;
    double correlation = 0.0;
    for (i = 0; i < NUM_ROWS; i++) {
        correlation += (data[i][column1] - mean) * (data[i][column2] - mean);
    }
    correlation /= (NUM_ROWS - 1);
    printf("Correlation between column %d and column %d: %.2f\n", column1, column2, correlation);

    return 0;
}