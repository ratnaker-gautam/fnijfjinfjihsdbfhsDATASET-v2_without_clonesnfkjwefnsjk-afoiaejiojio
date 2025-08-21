//Falcon2-11B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Claude Shannon
#include<stdio.h>
#include<math.h>

int main() {
    float num1, num2, result;
    char operation;

    printf("Scientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponent\n");
    printf("6. Square Root\n");
    printf("0. Exit\n");

    printf("Enter operation (1/2/3/4/5/6): ");
    scanf("%c", &operation);

    printf("Enter first number: ");
    scanf("%f", &num1);

    printf("Enter second number: ");
    scanf("%f", &num2);

    switch(operation) {
        case '1':
            result = num1 + num2;
            printf("Result: %.2f\n", result);
            break;

        case '2':
            result = num1 - num2;
            printf("Result: %.2f\n", result);
            break;

        case '3':
            result = num1 * num2;
            printf("Result: %.2f\n", result);
            break;

        case '4':
            result = num1 / num2;
            printf("Result: %.2f\n", result);
            break;

        case '5':
            result = pow(num1, num2);
            printf("Result: %.2f\n", result);
            break;

        case '6':
            result = sqrt(num1);
            printf("Result: %.2f\n", result);
            break;

        default:
            printf("Invalid operation\n");
            break;
    }

    return 0;
}