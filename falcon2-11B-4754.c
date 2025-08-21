//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

int main() {
    int choice, num1, num2, operator;
    float result;
    
    printf("Scientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponent\n");
    printf("6. Square root\n");
    printf("7. Logarithm\n");
    printf("8. Trigonometric functions\n");
    printf("9. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("Enter first number: ");
        scanf("%d", &num1);
        printf("Enter second number: ");
        scanf("%d", &num2);
        result = num1 + num2;
        printf("Result: %.2f\n", result);
    }
    else if (choice == 2) {
        printf("Enter first number: ");
        scanf("%d", &num1);
        printf("Enter second number: ");
        scanf("%d", &num2);
        result = num1 - num2;
        printf("Result: %.2f\n", result);
    }
    else if (choice == 3) {
        printf("Enter first number: ");
        scanf("%d", &num1);
        printf("Enter second number: ");
        scanf("%d", &num2);
        result = num1 * num2;
        printf("Result: %.2f\n", result);
    }
    else if (choice == 4) {
        printf("Enter first number: ");
        scanf("%d", &num1);
        printf("Enter second number: ");
        scanf("%d", &num2);
        result = num1 / num2;
        printf("Result: %.2f\n", result);
    }
    else if (choice == 5) {
        printf("Enter a number: ");
        scanf("%d", &num1);
        result = pow(num1, 2);
        printf("Result: %.2f\n", result);
    }
    else if (choice == 6) {
        printf("Enter a number: ");
        scanf("%d", &num1);
        result = sqrt(num1);
        printf("Result: %.2f\n", result);
    }
    else if (choice == 7) {
        printf("Enter a number: ");
        scanf("%d", &num1);
        result = log(num1);
        printf("Result: %.2f\n", result);
    }
    else if (choice == 8) {
        printf("Enter a number: ");
        scanf("%d", &num1);
        printf("Enter a number: ");
        scanf("%d", &num2);
        result = sin(num1);
        printf("Result: %.2f\n", result);
    }
    else if (choice == 9) {
        printf("Program terminated\n");
    }
    else {
        printf("Invalid choice. Please enter a valid choice.\n");
    }
    
    return 0;
}