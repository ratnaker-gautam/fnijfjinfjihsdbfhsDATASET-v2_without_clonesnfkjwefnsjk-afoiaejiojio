//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    int num1, num2, sum, diff, mult, div;
    float avg, stddev;
    char magic_number[20];

    // Initialize magic number
    sprintf(magic_number, "%d", MAGIC_NUMBER);

    // Ask user for first number
    printf("Enter first number: ");
    scanf("%d", &num1);

    // Ask user for second number
    printf("Enter second number: ");
    scanf("%d", &num2);

    // Calculate sum
    sum = num1 + num2;

    // Calculate difference
    diff = num1 - num2;

    // Calculate product
    mult = num1 * num2;

    // Calculate quotient
    div = num1 / num2;

    // Calculate average
    avg = (num1 + num2) / 2;

    // Calculate standard deviation
    stddev = sqrt(pow(diff, 2) / (num1 + num2 - avg * (avg - num1) * (avg - num2)));

    // Print results
    printf("Magic number: %s\n", magic_number);
    printf("Sum: %d\n", sum);
    printf("Difference: %d\n", diff);
    printf("Product: %d\n", mult);
    printf("Quotient: %d\n", div);
    printf("Average: %f\n", avg);
    printf("Standard Deviation: %f\n", stddev);

    return 0;
}