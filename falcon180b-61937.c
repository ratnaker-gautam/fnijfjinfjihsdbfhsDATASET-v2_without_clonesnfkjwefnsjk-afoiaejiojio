//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {

    int num1, num2, choice;
    double result;

    printf("Enter the first number: ");
    scanf("%d", &num1);

    printf("Enter the second number: ");
    scanf("%d", &num2);

    printf("Choose an operation:\n1. Addition\n2. Subtraction\n3. Multiplication\n4. Division\n5. Square root\n6. Power\n7. Factorial\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            result = num1 + num2;
            printf("The result is %d\n", result);
            break;
        case 2:
            result = num1 - num2;
            printf("The result is %d\n", result);
            break;
        case 3:
            result = num1 * num2;
            printf("The result is %d\n", result);
            break;
        case 4:
            if(num2 == 0) {
                printf("Division by zero is not allowed.\n");
            } else {
                result = num1 / num2;
                printf("The result is %d\n", result);
            }
            break;
        case 5:
            result = sqrt(num1);
            printf("The square root of %d is %d\n", num1, result);
            break;
        case 6:
            result = pow(num1, num2);
            printf("The result is %d\n", result);
            break;
        case 7:
            result = factorial(num1);
            printf("The factorial of %d is %d\n", num1, result);
            break;
        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}

int factorial(int n) {
    int result = 1;
    for(int i = 1; i <= n; i++) {
        result *= i;
    }
    return result;
}