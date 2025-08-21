//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define NUM_BITS 5

int main() {
    int arr[SIZE];
    int i, j, k, bit;
    int sum = 0;
    int max = 0;
    int min = 0;
    int count = 0;

    // Initialize array with random values
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 32;
    }

    // Count the number of bits in each element
    for (i = 0; i < SIZE; i++) {
        bit = 0;
        for (j = 0; j < NUM_BITS; j++) {
            if ((arr[i] >> j) & 1) {
                bit++;
            }
        }
        if (bit > max) {
            max = bit;
        }
        if (bit < min) {
            min = bit;
        }
        count += bit;
    }

    // Calculate the sum of all elements
    for (i = 0; i < SIZE; i++) {
        sum += arr[i];
    }

    // Print the results
    printf("The sum of all elements is: %d\n", sum);
    printf("The average number of bits in each element is: %.2f\n", (float)count / SIZE);
    printf("The minimum number of bits in an element is: %d\n", min);
    printf("The maximum number of bits in an element is: %d\n", max);

    return 0;
}