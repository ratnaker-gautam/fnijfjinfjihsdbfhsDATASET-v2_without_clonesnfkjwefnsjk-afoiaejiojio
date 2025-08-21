//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NUM 1000000

int main(void) {
    int arr[MAX_NUM];
    int num, i, j, k;

    // Fill array with random numbers
    for (i = 0; i < MAX_NUM; i++) {
        arr[i] = rand() % 10;
    }

    // Count number of occurrences of each number
    for (i = 0; i < 10; i++) {
        num = i;
        for (j = 0; j < MAX_NUM; j++) {
            if (arr[j] == num) {
                arr[j] = -1;
            }
        }
        for (j = 0; j < MAX_NUM; j++) {
            if (arr[j]!= -1) {
                arr[j] = num;
            }
        }
    }

    // Print array
    for (i = 0; i < MAX_NUM; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort array using bitonic sort
    for (k = 1; k <= (MAX_NUM / 2); k *= 2) {
        for (i = 0; i < MAX_NUM; i += 2 * k) {
            for (j = i; j < i + k - 1; j++) {
                if (arr[j] > arr[j + k]) {
                    int temp = arr[j];
                    arr[j] = arr[j + k];
                    arr[j + k] = temp;
                }
            }
        }
        for (i = 0; i < MAX_NUM; i += 2 * k) {
            for (j = i; j < i + k - 1; j++) {
                if (arr[j] > arr[j + k]) {
                    int temp = arr[j];
                    arr[j] = arr[j + k];
                    arr[j + k] = temp;
                }
            }
        }
        for (i = 0; i < MAX_NUM; i += 2 * k) {
            for (j = i; j < i + k - 1; j++) {
                if (arr[j] > arr[j + k]) {
                    int temp = arr[j];
                    arr[j] = arr[j + k];
                    arr[j + k] = temp;
                }
            }
        }
    }

    // Print sorted array
    for (i = 0; i < MAX_NUM; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}