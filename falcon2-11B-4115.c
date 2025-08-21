//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: safe
#include <stdio.h>
#include <math.h>

#define MAX_NUM_DIGITS 10

int main() {
    char operation;
    int num1, num2, result;
    int num_digits1, num_digits2;

    printf("Scientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square Root\n");
    printf("7. Factorial\n");
    printf("8. Exit\n");

    while (1) {
        printf("\nSelect operation: ");
        scanf("%c", &operation);

        switch (operation) {
            case '1':
                printf("Enter first number: ");
                scanf("%d", &num1);
                printf("Enter second number: ");
                scanf("%d", &num2);
                result = num1 + num2;
                printf("Result: %d\n", result);
                break;

            case '2':
                printf("Enter first number: ");
                scanf("%d", &num1);
                printf("Enter second number: ");
                scanf("%d", &num2);
                result = num1 - num2;
                printf("Result: %d\n", result);
                break;

            case '3':
                printf("Enter first number: ");
                scanf("%d", &num1);
                printf("Enter second number: ");
                scanf("%d", &num2);
                result = num1 * num2;
                printf("Result: %d\n", result);
                break;

            case '4':
                printf("Enter first number: ");
                scanf("%d", &num1);
                printf("Enter second number: ");
                scanf("%d", &num2);
                result = num1 / num2;
                if (result < 0) {
                    printf("Error: Division by zero\n");
                    break;
                }
                printf("Result: %.2f\n", result);
                break;

            case '5':
                printf("Enter first number: ");
                scanf("%d", &num1);
                printf("Enter second number: ");
                scanf("%d", &num2);
                result = pow(num1, num2);
                printf("Result: %.2f\n", result);
                break;

            case '6':
                printf("Enter number: ");
                scanf("%d", &num1);
                result = sqrt(num1);
                printf("Result: %.2f\n", result);
                break;

            case '7':
                printf("Enter number: ");
                scanf("%d", &num1);
                result = 1;
                for (int i = 2; i <= num1; i++) {
                    result *= i;
                }
                printf("Result: %d\n", result);
                break;

            case '8':
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid operation\n");
                break;
        }
    }

    return 0;
}