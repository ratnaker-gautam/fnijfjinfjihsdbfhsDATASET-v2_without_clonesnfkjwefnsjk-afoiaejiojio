//Falcon-180B DATASET v1.0 Category: Educational ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MIN_VALUE 1
#define MAX_VALUE 100

int main() {
    int numbers[MAX_NUMBERS];
    int num_elements = 0;
    int sum = 0;
    int average;
    int max_value = MIN_VALUE;
    int min_value = MAX_VALUE;

    // Seed the random number generator with the current time
    srand(time(NULL));

    // Generate random numbers and add them to the array
    for (int i = 0; i < MAX_NUMBERS && num_elements < MAX_NUMBERS; i++) {
        int value = rand() % (MAX_VALUE - MIN_VALUE + 1) + MIN_VALUE;
        numbers[num_elements++] = value;

        // Update max and min values if necessary
        if (value > max_value) {
            max_value = value;
        }
        if (value < min_value) {
            min_value = value;
        }
    }

    // Calculate the sum and average of the numbers
    for (int i = 0; i < num_elements; i++) {
        sum += numbers[i];
    }
    average = sum / num_elements;

    // Print the results
    printf("Generated %d random numbers between %d and %d:\n", num_elements, MIN_VALUE, MAX_VALUE);
    for (int i = 0; i < num_elements; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", (double) average / num_elements);
    printf("Max value: %d\n", max_value);
    printf("Min value: %d\n", min_value);

    return 0;
}