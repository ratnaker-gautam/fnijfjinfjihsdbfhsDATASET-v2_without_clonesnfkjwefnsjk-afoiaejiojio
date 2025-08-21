//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_NUMBER 42

int main() {
    int num1, num2, sum, product, square;
    char op;
    float average;
    double pi = 3.14159;

    printf("Welcome to the Arithmetic Adventure! \n");

    // Get the first number from the user
    printf("Enter the first number: ");
    scanf("%d", &num1);

    // Get the second number from the user
    printf("Enter the second number: ");
    scanf("%d", &num2);

    // Get the operation from the user (++, --, +, -, *, /, %)
    printf("Enter the operation (+, -, *, /, %): ");
    scanf(" %c", &op);

    // Perform the operation
    if (op == '+') {
        sum = num1 + num2;
    } else if (op == '-') {
        sum = num1 - num2;
    } else if (op == '*') {
        product = num1 * num2;
    } else if (op == '/') {
        if (num2 == 0) {
            printf("Error: division by zero!\n");
            return 1;
        }
        product = num1 / num2;
    } else if (op == '%') {
        product = fmod(num1, num2);
    } else {
        printf("Invalid operation!\n");
        return 1;
    }

    // Check if the user wants to square the result
    printf("Do you want to square the result? (y/n): ");
    scanf(" %c", &op);
    if (op == 'y') {
        square = pow(sum, 2);
    } else {
        square = sum;
    }

    // Calculate the average
    average = (float)sum / MAGIC_NUMBER;

    // Print the results
    printf("The result of %d + %d is %d\n", num1, num2, sum);
    printf("The result of %d * %d is %d\n", num1, num2, product);
    printf("The result of %d / %d is %f\n", num1, num2, average);
    printf("The result of %d %s %d is %d\n", num1, op, num2, square);

    return 0;
}