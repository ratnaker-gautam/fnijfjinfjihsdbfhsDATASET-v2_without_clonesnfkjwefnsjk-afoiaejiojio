//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_SIZE 1000000

int main() {
    int size = MAX_SIZE;
    int *array = malloc(sizeof(int) * size);

    if (array == NULL) {
        printf("Error: Memory allocation failed.\n");
        exit(1);
    }

    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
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

    double average = (double) sum / size;

    printf("Average: %.2f\n", average);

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

    printf("Minimum: %d\n", min);
    printf("Maximum: %d\n", max);

    int count = 0;
    for (int i = 0; i < size; i++) {
        if (array[i] == 0) {
            count++;
        }
    }

    printf("Number of zeros: %d\n", count);

    free(array);

    return 0;
}