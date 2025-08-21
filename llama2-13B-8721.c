//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAGIC_NUMBER 42

int main() {
    int num1, num2, sum;
    char magic = MAGIC_NUMBER;

    printf("Welcome to the Arithmetic Adventure! \n");

    // Question 1: Addition
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = num1 + num2;
    printf("The sum is: %d\n", sum);

    // Question 2: Subtraction
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = num1 - num2;
    printf("The difference is: %d\n", sum);

    // Question 3: Multiplication
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = num1 * num2;
    printf("The product is: %d\n", sum);

    // Question 4: Division
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    if (num2 == 0) {
        printf("Error: cannot divide by zero! \n");
    } else {
        sum = num1 / num2;
        printf("The quotient is: %d\n", sum);
    }

    // Question 5: Modulus
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = num1 % num2;
    printf("The remainder is: %d\n", sum);

    // Question 6: Exponentiation
    printf("Enter two numbers: ");
    scanf("%d%d", &num1, &num2);
    sum = pow(num1, num2);
    printf("The result is: %d\n", sum);

    // Question 7: Factorial
    printf("Enter a number: ");
    scanf("%d", &num1);
    sum = factorial(num1);
    printf("The factorial is: %d\n", sum);

    return 0;
}

int factorial(int n) {
    if (n == 0) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}