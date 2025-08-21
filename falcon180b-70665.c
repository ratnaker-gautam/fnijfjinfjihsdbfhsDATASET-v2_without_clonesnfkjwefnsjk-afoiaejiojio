//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define MAX_VALUE 100
#define MIN_VALUE 1

void create_array(int arr[], int size) {
    int i;

    for (i = 0; i < size; i++) {
        arr[i] = rand() % MAX_VALUE + MIN_VALUE;
    }
}

void print_array(int arr[], int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");
}

int main() {
    int arr1[SIZE], arr2[SIZE], sum[SIZE];
    int i, j, k, carry;

    srand(time(NULL)); // seed random number generator with current time

    create_array(arr1, SIZE); // create first array with random integers
    create_array(arr2, SIZE); // create second array with random integers

    printf("Array 1:\n");
    print_array(arr1, SIZE);

    printf("Array 2:\n");
    print_array(arr2, SIZE);

    for (i = 0; i < SIZE; i++) {
        carry = 0;

        for (j = 0; j < SIZE; j++) {
            sum[i] += arr1[j] * arr2[i] + carry;
            carry = sum[i] / 10;
            sum[i] %= 10;
        }
    }

    printf("Multiplication result:\n");

    for (i = SIZE - 1; i >= 0; i--) {
        for (j = SIZE - 1; j >= 0; j--) {
            printf("%d", sum[i * SIZE + j]);
        }
    }

    return 0;
}