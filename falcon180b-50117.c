//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_NUMBERS 1000
#define MAX_DIGITS 20

int main() {
    int num_numbers;
    int num_digits;
    int *numbers;
    int i, j, k;
    double sum = 0.0;
    clock_t start_time, end_time;

    // Get number of numbers and digits from user
    printf("Enter the number of numbers: ");
    scanf("%d", &num_numbers);
    printf("Enter the number of digits: ");
    scanf("%d", &num_digits);

    // Allocate memory for numbers array
    numbers = (int *) malloc(num_numbers * sizeof(int));

    // Get numbers from user
    for (i = 0; i < num_numbers; i++) {
        printf("Enter number %d: ", i+1);
        scanf("%d", &numbers[i]);
    }

    // Calculate sum of numbers
    for (i = 0; i < num_numbers; i++) {
        for (j = 0; j < num_digits; j++) {
            sum += pow(numbers[i], j+1);
        }
    }

    // Calculate time taken for calculation
    start_time = clock();
    for (k = 0; k < 100000; k++) {
        sum += pow(numbers[0], num_digits);
    }
    end_time = clock();
    double time_taken = (double) (end_time - start_time) / CLOCKS_PER_SEC;

    // Print results
    printf("The sum of the numbers raised to the power of %d is: %.0f\n", num_digits, sum);
    printf("Time taken for calculation: %.2f seconds\n", time_taken);

    return 0;
}