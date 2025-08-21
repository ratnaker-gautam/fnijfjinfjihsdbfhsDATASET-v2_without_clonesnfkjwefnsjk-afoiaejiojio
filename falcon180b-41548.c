//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void print_pattern(int arr[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int arr[ROWS][COLS];
    int max = 100;
    int min = 1;

    // Initialize array with random numbers between min and max
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            arr[i][j] = rand() % (max - min + 1) + min;
        }
    }

    // Print initial pattern
    printf("Initial pattern:\n");
    print_pattern(arr);

    // Sort array in ascending order
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS - 1; j++) {
            for (int k = 0; k < COLS - j - 1; k++) {
                if (arr[i][k] > arr[i][k + 1]) {
                    int temp = arr[i][k];
                    arr[i][k] = arr[i][k + 1];
                    arr[i][k + 1] = temp;
                }
            }
        }
    }

    // Print sorted pattern
    printf("\nSorted pattern:\n");
    print_pattern(arr);

    return 0;
}