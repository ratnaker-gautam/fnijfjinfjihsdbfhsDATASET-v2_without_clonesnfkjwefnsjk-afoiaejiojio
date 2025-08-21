//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: satisfied
#include <stdio.h>
#include <math.h>

int main(void) {
    int choice, num1, num2, result;

    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square Root\n");
    printf("7. Quit\n");

    do {
        printf("\nSelect an operation: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter first number: ");
            scanf("%d", &num1);
            printf("Enter second number: ");
            scanf("%d", &num2);
            result = num1 + num2;
            printf("Result: %d\n", result);
        } else if (choice == 2) {
            printf("Enter first number: ");
            scanf("%d", &num1);
            printf("Enter second number: ");
            scanf("%d", &num2);
            result = num1 - num2;
            printf("Result: %d\n", result);
        } else if (choice == 3) {
            printf("Enter first number: ");
            scanf("%d", &num1);
            printf("Enter second number: ");
            scanf("%d", &num2);
            result = num1 * num2;
            printf("Result: %d\n", result);
        } else if (choice == 4) {
            printf("Enter dividend: ");
            scanf("%d", &num1);
            printf("Enter divisor: ");
            scanf("%d", &num2);
            result = num1 / num2;
            printf("Result: %.2f\n", result);
        } else if (choice == 5) {
            printf("Enter base: ");
            scanf("%d", &num1);
            printf("Enter exponent: ");
            scanf("%d", &num2);
            result = pow(num1, num2);
            printf("Result: %.2f\n", result);
        } else if (choice == 6) {
            printf("Enter number: ");
            scanf("%d", &num1);
            result = sqrt(num1);
            printf("Result: %.2f\n", result);
        } else if (choice == 7) {
            printf("Thank you for using the calculator!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    } while (1);

    return 0;
}