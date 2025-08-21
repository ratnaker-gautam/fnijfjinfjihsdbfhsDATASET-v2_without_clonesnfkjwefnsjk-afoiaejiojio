//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MIN_VALUE -100
#define MAX_VALUE 100

int main() {
    int numbers[MAX_NUMBERS];
    int num_elements;
    int sum = 0;
    int avg;
    int max = MIN_VALUE;
    int min = MAX_VALUE;

    // Generate random numbers
    srand(time(NULL));
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
    }

    // Sort the numbers in ascending order
    for (int i = 0; i < MAX_NUMBERS - 1; i++) {
        for (int j = i + 1; j < MAX_NUMBERS; j++) {
            if (numbers[i] > numbers[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }

    // Calculate the sum, average, max, and min of the numbers
    for (int i = 0; i < MAX_NUMBERS; i++) {
        sum += numbers[i];
        if (numbers[i] > max) {
            max = numbers[i];
        }
        if (numbers[i] < min) {
            min = numbers[i];
        }
    }
    avg = sum / MAX_NUMBERS;

    // Print the results
    printf("Sorted numbers:\n");
    for (int i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", (double) avg / MAX_NUMBERS);
    printf("Max: %d\n", max);
    printf("Min: %d\n", min);

    return 0;
}