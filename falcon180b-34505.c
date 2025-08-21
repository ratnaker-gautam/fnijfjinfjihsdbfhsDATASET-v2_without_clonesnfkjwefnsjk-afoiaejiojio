//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int num1, num2, sum, diff, prod, quot, rem;
    double sqrt1, sqrt2, pow1, pow2;
    char choice;

    printf("Welcome to the Arithmetic Calculator!\n");
    printf("Please enter your first number: ");
    scanf("%d", &num1);
    printf("Please enter your second number: ");
    scanf("%d", &num2);

    printf("\nChoose an operation:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Square root of first number\n");
    printf("6. Square root of second number\n");
    printf("7. Power of first number\n");
    printf("8. Power of second number\n");
    scanf(" %c", &choice);

    switch(choice) {
        case '1':
            sum = num1 + num2;
            printf("\nThe sum of %d and %d is %d.\n", num1, num2, sum);
            break;
        case '2':
            diff = num1 - num2;
            printf("\nThe difference between %d and %d is %d.\n", num1, num2, diff);
            break;
        case '3':
            prod = num1 * num2;
            printf("\nThe product of %d and %d is %d.\n", num1, num2, prod);
            break;
        case '4':
            if(num2 == 0) {
                printf("\nCannot divide by zero!");
            } else {
                quot = num1 / num2;
                rem = num1 % num2;
                printf("\nThe quotient of %d and %d is %d with a remainder of %d.\n", num1, num2, quot, rem);
            }
            break;
        case '5':
            sqrt1 = sqrt(num1);
            printf("\nThe square root of %d is %.2f.\n", num1, sqrt1);
            break;
        case '6':
            sqrt2 = sqrt(num2);
            printf("\nThe square root of %d is %.2f.\n", num2, sqrt2);
            break;
        case '7':
            pow1 = pow(num1, num2);
            printf("\n%d raised to the power of %d is %.2f.\n", num1, num2, pow1);
            break;
        case '8':
            pow2 = pow(num2, num1);
            printf("\n%d raised to the power of %d is %.2f.\n", num2, num1, pow2);
            break;
        default:
            printf("\nInvalid choice! Please choose a valid operation.\n");
    }

    return 0;
}