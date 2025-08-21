//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NUMBERS 1000
#define MIN_NUMBER -1000
#define MAX_NUMBER 1000

int main() {
    int number_count = 0;
    int numbers[MAX_NUMBERS];
    int i;

    // Populate array with random numbers
    srand(time(NULL));
    for (i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % (MAX_NUMBER - MIN_NUMBER + 1) + MIN_NUMBER;
        printf("%d ", numbers[i]);
    }
    printf("\n");

    // Sort the array in ascending order
    for (i = 0; i < MAX_NUMBERS - 1; i++) {
        for (int j = i + 1; j < MAX_NUMBERS; j++) {
            if (numbers[i] > numbers[j]) {
                int temp = numbers[i];
                numbers[i] = numbers[j];
                numbers[j] = temp;
            }
        }
    }

    // Calculate the sum of all elements in the array
    int sum = 0;
    for (i = 0; i < MAX_NUMBERS; i++) {
        sum += numbers[i];
    }

    // Calculate the average of all elements in the array
    double average = (double) sum / MAX_NUMBERS;

    // Calculate the square of each element in the array and store it in a new array
    int squares[MAX_NUMBERS];
    for (i = 0; i < MAX_NUMBERS; i++) {
        squares[i] = pow(numbers[i], 2);
    }

    // Calculate the product of all elements in the array
    int product = 1;
    for (i = 0; i < MAX_NUMBERS; i++) {
        product *= numbers[i];
    }

    // Calculate the factorial of each element in the array and store it in a new array
    int factorials[MAX_NUMBERS];
    for (i = 0; i < MAX_NUMBERS; i++) {
        factorials[i] = 1;
        for (int j = 1; j <= numbers[i]; j++) {
            factorials[i] *= j;
        }
    }

    // Calculate the standard deviation of the array
    double standard_deviation = 0;
    for (i = 0; i < MAX_NUMBERS; i++) {
        standard_deviation += pow(numbers[i] - average, 2);
    }
    standard_deviation = sqrt(standard_deviation / MAX_NUMBERS);

    // Print the results
    printf("Sorted array: ");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", average);
    printf("Square of each element: ");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", squares[i]);
    }
    printf("\n");
    printf("Product of all elements: %d\n", product);
    printf("Factorial of each element: ");
    for (i = 0; i < MAX_NUMBERS; i++) {
        printf("%d ", factorials[i]);
    }
    printf("\n");
    printf("Standard deviation: %.2f\n", standard_deviation);

    return 0;
}