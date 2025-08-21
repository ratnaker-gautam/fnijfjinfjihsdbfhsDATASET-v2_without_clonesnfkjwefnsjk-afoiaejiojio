//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: surprised
// Scientific Calculator Implementation in C

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int choice;
    float num1, num2, result;

    printf("Welcome to the Scientific Calculator!\n");
    printf("Enter your choice:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponents\n");
    printf("6. Logarithms\n");
    printf("7. Trigonometry\n");
    printf("8. Statistics\n");
    printf("9. Exit\n");

    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter two numbers to add: ");
            scanf("%f %f", &num1, &num2);
            result = num1 + num2;
            printf("Result: %.2f\n", result);
            break;
        case 2:
            printf("Enter two numbers to subtract: ");
            scanf("%f %f", &num1, &num2);
            result = num1 - num2;
            printf("Result: %.2f\n", result);
            break;
        case 3:
            printf("Enter two numbers to multiply: ");
            scanf("%f %f", &num1, &num2);
            result = num1 * num2;
            printf("Result: %.2f\n", result);
            break;
        case 4:
            printf("Enter two numbers to divide: ");
            scanf("%f %f", &num1, &num2);
            result = num1 / num2;
            printf("Result: %.2f\n", result);
            break;
        case 5:
            printf("Enter a number and its exponent: ");
            scanf("%f %f", &num1, &num2);
            result = pow(num1, num2);
            printf("Result: %.2f\n", result);
            break;
        case 6:
            printf("Enter a number and its logarithm base: ");
            scanf("%f %f", &num1, &num2);
            result = log(num1) / log(num2);
            printf("Result: %.2f\n", result);
            break;
        case 7:
            printf("Enter a number and its sine: ");
            scanf("%f %f", &num1, &num2);
            result = sin(num1);
            printf("Result: %.2f\n", result);
            break;
        case 8:
            printf("Enter a number and its standard deviation: ");
            scanf("%f %f", &num1, &num2);
            result = sqrt(pow(num1, 2) / num2);
            printf("Result: %.2f\n", result);
            break;
        case 9:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid choice. Try again.\n");
    }

    return 0;
}