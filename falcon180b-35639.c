//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20
#define MAX_TEMP 100
#define MIN_TEMP 0
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP)

int main() {
    int temp[ROWS][COLS];
    int i, j;

    // Initialize temperature array
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            temp[i][j] = MIN_TEMP + rand() % TEMP_RANGE;
        }
    }

    // Print initial temperature
    printf("Initial Temperature:\n");
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", temp[i][j]);
        }
        printf("\n");
    }

    int num_steps = 100;
    for (int step = 0; step < num_steps; step++) {
        // Update temperature
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                int left = temp[i][j - 1];
                int right = temp[i][j + 1];
                int top = temp[i - 1][j];
                int bottom = temp[i + 1][j];
                temp[i][j] = (left + right + top + bottom) / 4;
            }
        }

        // Print temperature
        printf("Step %d Temperature:\n", step + 1);
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                printf("%d ", temp[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}