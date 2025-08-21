//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mathematical
#include <stdio.h>

int main() {
    int num1, num2, result;
    char operator;
    printf("Scientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square Root\n");
    printf("Enter your choice: ");
    scanf("%d", &operator);
    printf("Enter first number: ");
    scanf("%d", &num1);
    printf("Enter second number: ");
    scanf("%d", &num2);
    switch (operator) {
        case 1:
            result = num1 + num2;
            break;
        case 2:
            result = num1 - num2;
            break;
        case 3:
            result = num1 * num2;
            break;
        case 4:
            if (num2!= 0) {
                result = num1 / num2;
            } else {
                printf("Error: Division by zero");
            }
            break;
        case 5:
            result = pow(num1, num2);
            break;
        case 6:
            if (num1 >= 0) {
                result = sqrt(num1);
            } else {
                printf("Error: Square root of negative number");
            }
            break;
        default:
            printf("Error: Invalid operator");
    }
    printf("Result: %d\n", result);
    return 0;
}