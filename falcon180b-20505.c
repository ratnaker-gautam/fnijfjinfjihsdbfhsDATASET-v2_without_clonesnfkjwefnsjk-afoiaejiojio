//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int rows, cols, i, j, k, sum = 0;
    int arr[10][10];

    //initialize the array with random numbers
    srand(time(0));
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            arr[i][j] = rand() % 100;
        }
    }

    //print the original array
    printf("Original Array:\n");
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    //calculate the sum of each row and column
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            sum += arr[i][j];
        }
        printf("Sum of row %d: %d\n", i+1, sum);
        sum = 0;
    }

    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            sum += arr[j][i];
        }
        printf("Sum of column %d: %d\n", i+1, sum);
        sum = 0;
    }

    //print the final array
    printf("\nFinal Array:\n");
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    return 0;
}