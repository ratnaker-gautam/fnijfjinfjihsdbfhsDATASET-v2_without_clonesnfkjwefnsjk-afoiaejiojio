//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 10

int main() {
    int arr[N] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int i, j, k;

    // Exercise 1: Print the array in reverse order
    for (i = 0; i < N; i++) {
        printf("%d ", arr[N - i - 1]);
    }

    // Exercise 2: Find the first pair of equal elements in the array
    for (i = 0; i < N - 1; i++) {
        for (j = i + 1; j < N; j++) {
            if (arr[i] == arr[j]) {
                printf("Equal elements found: %d and %d\n", arr[i], arr[j]);
                break;
            }
        }
        if (j == N) {
            printf("No equal elements found\n");
        }
    }

    // Exercise 3: Find the maximum element in the array
    int max = arr[0];
    for (i = 1; i < N; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    printf("Maximum element: %d\n", max);

    // Exercise 4: Find the sum of the first half of the array
    int sum = 0;
    for (i = 0; i < N / 2; i++) {
        sum += arr[i];
    }
    printf("Sum of first half: %d\n", sum);

    // Exercise 5: Find the product of the first half of the array
    int product = 1;
    for (i = 0; i < N / 2; i++) {
        product *= arr[i];
    }
    printf("Product of first half: %d\n", product);

    return 0;
}