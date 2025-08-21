//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 10

int main() {
    int i, j, k, n, m;
    int arr[SIZE][SIZE];
    int sum = 0;
    double avg;
    srand(time(NULL));

    // Initialize array with random values
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            arr[i][j] = rand() % 100;
        }
    }

    // Print initial array
    printf("Initial Array:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    // Ask user for number of iterations
    printf("Enter number of iterations: ");
    scanf("%d", &n);

    // Perform n iterations of matrix multiplication
    for (m = 0; m < n; m++) {
        // Reset array for each iteration
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                arr[i][j] = rand() % 100;
            }
        }

        // Perform matrix multiplication
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                for (k = 0; k < SIZE; k++) {
                    arr[i][j] += arr[i][k] * arr[k][j];
                }
            }
        }
    }

    // Print final array
    printf("Final Array:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }

    // Calculate average of final array
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            sum += arr[i][j];
        }
    }
    avg = (double) sum / (SIZE * SIZE);

    // Print average
    printf("Average: %.2f\n", avg);

    return 0;
}