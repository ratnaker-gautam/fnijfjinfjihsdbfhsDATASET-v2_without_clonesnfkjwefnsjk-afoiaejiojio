//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int num1, num2, sum;
    float average;

    printf("Welcome to the Math Challenge!\n");

    // Exercise 1: Addition
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = num1 + num2;
    printf("The sum is: %d\n", sum);

    // Exercise 2: Subtraction
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = num1 - num2;
    printf("The difference is: %d\n", sum);

    // Exercise 3: Multiplication
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = num1 * num2;
    printf("The product is: %d\n", sum);

    // Exercise 4: Division
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    if (num2 == 0) {
        printf("Error: cannot divide by zero\n");
    } else {
        sum = num1 / num2;
        printf("The quotient is: %f\n", sum);
    }

    // Exercise 5: Modulus
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = num1 % num2;
    printf("The remainder is: %d\n", sum);

    // Exercise 6: Power
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = pow(num1, num2);
    printf("The result is: %f\n", sum);

    // Exercise 7: Roots
    printf("Enter a number: ");
    scanf("%d", &num1);
    average = sqrt(num1);
    printf("The square root is: %f\n", average);

    return 0;
}