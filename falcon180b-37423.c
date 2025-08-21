//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10000000

int main() {
    int size = MAX_SIZE;
    int *array = (int *)malloc(size * sizeof(int));
    if (array == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 256;
    }

    printf("Original array:\n");
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += array[i];
    }

    printf("Sum of all elements: %d\n", sum);

    int product = 1;
    for (int i = 0; i < size; i++) {
        product *= array[i];
    }

    printf("Product of all elements: %d\n", product);

    int min = array[0];
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < min) {
            min = array[i];
        }
        if (array[i] > max) {
            max = array[i];
        }
    }

    printf("Minimum element: %d\n", min);
    printf("Maximum element: %d\n", max);

    int count = 0;
    for (int i = 0; i < size; i++) {
        if (array[i] == min) {
            count++;
        }
    }

    printf("Number of occurrences of minimum element: %d\n", count);

    free(array);
    return 0;
}