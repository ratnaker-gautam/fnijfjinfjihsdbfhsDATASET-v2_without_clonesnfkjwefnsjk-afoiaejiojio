//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 1000

int main() {
    int numbers[MAX_NUMBERS];
    int i, n, sum = 0;
    double average;

    srand(time(NULL));

    /* Fill the array with random numbers between 1 and 100 */
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100 + 1;
    }

    printf("Original array:\n");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    /* Sort the array in ascending order */
    for (i = 0; i < MAX_NUMBERS - 1; i++) {
        for (n = i + 1; n < MAX_NUMBERS; n++) {
            if (numbers[i] > numbers[n]) {
                int temp = numbers[i];
                numbers[i] = numbers[n];
                numbers[n] = temp;
            }
        }
    }

    printf("Sorted array:\n");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    /* Calculate the sum and average of the sorted array */
    for (i = 0; i < MAX_NUMBERS; i++) {
        sum += numbers[i];
    }
    average = (double) sum / MAX_NUMBERS;

    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", average);

    return 0;
}